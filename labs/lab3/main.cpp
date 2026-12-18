#include "wav.h"

#include <iostream>
#include <string>
#include <vector>

static void remove_quotes(std::string& path) {
    if (path.size() >= 2 && path.front() == '"' && path.back() == '"') {
        path = path.substr(1, path.size() - 2);
    }
}

int main() {
    int mode = 0;
    std::cout << "1 - generate tone (input.wav)\n";
    std::cout << "2 - process your own WAV: volume + fade in/out\n";
    std::cout << "Choice: ";
    std::cin >> mode;

    if (mode == 1) {
        double freq = 440.0;
        double seconds = 2.0;
        double amp = 0.8;
        uint32_t rate = 44100;

        std::cout << "Frequency, Hz: ";
        std::cin >> freq;
        std::cout << "Duration, s: ";
        std::cin >> seconds;
        std::cout << "Amplitude (0..1, use 2.0 to test clipping): ";
        std::cin >> amp;

        std::vector<int16_t> data;
        make_sine(data, rate, freq, seconds, amp);
        if (write_wav("input.wav", data, rate)) {
            std::cout << "Saved input.wav, samples: " << data.size() << "\n";
        }
    } else if (mode == 2) {
        std::string in_path;
        std::string out_path;
        double k = 1.0;
        double fade_sec = 1.0;

        std::cin.ignore(1000, '\n');
        std::cout << "Input WAV path: ";
        std::getline(std::cin, in_path);
        std::cout << "Output path (for example output.wav): ";
        std::getline(std::cin, out_path);
        std::cout << "Volume factor (1 = unchanged): ";
        std::cin >> k;
        std::cout << "Fade in and fade out duration, s: ";
        std::cin >> fade_sec;

        remove_quotes(in_path);
        remove_quotes(out_path);

        std::vector<int16_t> data;
        uint32_t rate = 0;
        if (!read_wav(in_path, data, rate)) {
            return 1;
        }

        std::cout << "Rate: " << rate << " Hz, samples: " << data.size()
                  << ", duration: " << static_cast<double>(data.size()) / rate << " s\n";

        change_volume(data, k);
        apply_fade(data, static_cast<std::size_t>(fade_sec * rate));

        if (!write_wav(out_path, data, rate)) {
            return 1;
        }
        std::cout << "Done: " << out_path << "\n";
    } else {
        std::cout << "Unknown mode\n";
    }

    return 0;
}