#include "wav.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>
#include <exception>

struct Params {
    double      freq        = 440.0;
    double      seconds     = 3.0;
    double      amp         = 0.5;
    double      volume      = 2.0;
    double      fade_in_ms  = 500.0;
    double      fade_out_ms = 500.0;
    uint32_t    rate        = 44100;
    std::string in_path     = "";
    std::string out_path    = "output.wav";
};

static std::string trim(const std::string& s) {
    std::size_t b = 0;
    std::size_t e = s.size();
    while (b < e && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r')) {
        ++b;
    }
    while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\t' || s[e - 1] == '\r')) {
        --e;
    }
    return s.substr(b, e - b);
}

// Allow comma as decimal separator: 0,5 -> 0.5
static std::string fix_comma(std::string s) {
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == ',') {
            s[i] = '.';
        }
    }
    return s;
}

// All ask_* return false on end of input (Ctrl+Z / Ctrl+D)
static bool ask_double(const std::string& prompt, double& value, double lo, double hi) {
    while (true) {
        std::cout << prompt << " [" << value << "] (" << lo << " .. " << hi << "): ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        line = fix_comma(trim(line));
        if (line.empty()) {
            return true;                       // keep default
        }
        try {
            std::size_t pos = 0;
            double v = std::stod(line, &pos);
            if (pos != line.size()) {
                std::cout << "  Unexpected characters, try again.\n";
                continue;
            }
            if (v < lo || v > hi) {
                std::cout << "  Out of range, try again.\n";
                continue;
            }
            value = v;
            return true;
        } catch (const std::exception& e) {
            std::cout << "  Not a number, try again.\n";
        }
    }
}

static bool ask_uint(const std::string& prompt, uint32_t& value, uint32_t lo, uint32_t hi) {
    while (true) {
        std::cout << prompt << " [" << value << "] (" << lo << " .. " << hi << "): ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        line = trim(line);
        if (line.empty()) {
            return true;
        }
        try {
            std::size_t pos = 0;
            unsigned long v = std::stoul(line, &pos);
            if (pos != line.size()) {
                std::cout << "  Unexpected characters, try again.\n";
                continue;
            }
            if (v < lo || v > hi) {
                std::cout << "  Out of range, try again.\n";
                continue;
            }
            value = static_cast<uint32_t>(v);
            return true;
        } catch (const std::exception& e) {
            std::cout << "  Not a number, try again.\n";
        }
    }
}

static bool ask_path(const std::string& prompt, std::string& value) {
    while (true) {
        std::cout << prompt << " [" << value << "]: ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        line = trim(line);
        if (line.empty()) {
            if (!value.empty()) {
                return true;
            }
            std::cout << "  Path cannot be empty.\n";
            continue;
        }
        value = line;
        return true;
    }
}

static bool ask_yes_no(const std::string& prompt, bool& value) {
    while (true) {
        std::cout << prompt << " [" << (value ? "y" : "n") << "]: ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        line = trim(line);
        if (line.empty()) {
            return true;
        }
        if (line == "y" || line == "Y" || line == "yes") {
            value = true;
            return true;
        }
        if (line == "n" || line == "N" || line == "no") {
            value = false;
            return true;
        }
        std::cout << "  Enter y or n.\n";
    }
}

static bool run_once() {
    Params p;

    bool generate = true;
    if (!ask_yes_no("Generate sine tone (n = read existing WAV)", generate)) {
        return false;
    }

    if (generate) {
        if (!ask_uint("Sample rate, Hz", p.rate, 1000, 192000)) {
            return false;
        }
        if (!ask_double("Frequency, Hz", p.freq, 0.1, p.rate / 2.0)) {
            return false;
        }
        if (!ask_double("Duration, s", p.seconds, 0.01, 600.0)) {
            return false;
        }
        if (!ask_double("Amplitude (0..1, >1 = clipping)", p.amp, 0.0, 10.0)) {
            return false;
        }
    } else {
        p.in_path = "input.wav";
        if (!ask_path("Input WAV file (16-bit mono PCM)", p.in_path)) {
            return false;
        }
    }

    if (!ask_double("Volume factor", p.volume, 0.0, 100.0)) {
        return false;
    }
    if (!ask_double("Fade in, ms", p.fade_in_ms, 0.0, 600000.0)) {
        return false;
    }
    if (!ask_double("Fade out, ms", p.fade_out_ms, 0.0, 600000.0)) {
        return false;
    }
    if (!ask_path("Output WAV file", p.out_path)) {
        return false;
    }

    std::vector<int16_t> data;
    uint32_t rate = p.rate;

    if (generate) {
        data = make_sine(p.freq, p.seconds, p.amp, rate);
        if (!write_wav("input.wav", data, rate)) {
            return true;                       // keep dialog alive
        }
    } else {
        if (!read_wav(p.in_path, data, rate)) {
            return true;
        }
    }
    if (data.empty()) {
        std::cerr << "Error: no samples to process\n";
        return true;
    }

    std::vector<int16_t> loud = data;
    change_volume(loud, p.volume);
    std::size_t clipped = count_clipped(loud);
    write_wav("volume.wav", loud, rate);

    std::size_t in_samples  = static_cast<std::size_t>(rate * (p.fade_in_ms  / 1000.0));
    std::size_t out_samples = static_cast<std::size_t>(rate * (p.fade_out_ms / 1000.0));
    std::size_t limit = loud.size() / 2;
    std::size_t applied_in  = (in_samples  > limit) ? limit : in_samples;
    std::size_t applied_out = (out_samples > limit) ? limit : out_samples;

    std::vector<int16_t> faded = loud;
    apply_fade(faded, in_samples, out_samples);
    if (!write_wav(p.out_path, faded, rate)) {
        return true;
    }

    std::cout << "\n--- Result ---\n";
    std::cout << "Source        : ";
    if (generate) {
        std::cout << "sine " << p.freq << " Hz, " << p.seconds
                  << " s, amp " << p.amp << "\n";
    } else {
        std::cout << p.in_path << "\n";
    }
    std::cout << "Sample rate   : " << rate << " Hz\n";
    std::cout << "Samples       : " << data.size() << "\n";
    std::cout << "Duration      : "
              << static_cast<double>(data.size()) / rate << " s\n";
    std::cout << "Volume factor : " << p.volume << "\n";
    std::cout << "Clipped peaks : " << clipped << "\n";
    std::cout << "Fade in       : " << p.fade_in_ms << " ms -> "
              << applied_in << " samples\n";
    std::cout << "Fade out      : " << p.fade_out_ms << " ms -> "
              << applied_out << " samples\n";
    if (applied_in != in_samples || applied_out != out_samples) {
        std::cout << "Note          : fade zones trimmed to N/2 (no overlap)\n";
    }
    std::cout << "Files         : ";
    if (generate) {
        std::cout << "input.wav, ";
    }
    std::cout << "volume.wav, " << p.out_path << "\n\n";
    return true;
}

int main() {
    std::cout << std::fixed << std::setprecision(2);

    while (true) {
        if (!run_once()) {
            break;
        }
        bool again = false;
        if (!ask_yes_no("Run again", again)) {
            break;
        }
        if (!again) {
            break;
        }
        std::cout << "\n";
    }

    return 0;
}