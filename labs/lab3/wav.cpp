#include "wav.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>

static const double PI = 3.14159265358979323846;

int16_t clamp16(int v) {
    return static_cast<int16_t>(std::clamp(v, -32768, 32767));
}

static void set_tag(char* dst, const char* src) {
    for (int i = 0; i < 4; i++) {
        dst[i] = src[i];
    }
}

static bool check_tag(const char* tag, const char* want) {
    return std::string(tag, 4) == want;
}

bool read_wav(const std::string& path, std::vector<int16_t>& data, uint32_t& rate) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Cannot open file: " << path << "\n";
        return false;
    }

    char riff[4];
    char wave[4];
    uint32_t riff_size = 0;
    file.read(riff, 4);
    file.read(reinterpret_cast<char*>(&riff_size), 4);
    file.read(wave, 4);
    if (!file || !check_tag(riff, "RIFF") || !check_tag(wave, "WAVE")) {
        std::cerr << "Not a RIFF/WAVE file\n";
        return false;
    }

    WavHeader header{};
    char id[4];
    uint32_t size = 0;
    uint32_t data_size = 0;
    bool got_fmt = false;
    bool got_data = false;

    while (file.read(id, 4) && file.read(reinterpret_cast<char*>(&size), 4)) {
        if (check_tag(id, "fmt ")) {
            file.read(reinterpret_cast<char*>(&header.audioFormat), 16);
            got_fmt = true;
            if (size > 16) {
                file.seekg(size - 16, std::ios::cur);
            }
        } else if (check_tag(id, "data")) {
            data_size = size;
            got_data = true;
            break;
        } else {
            file.seekg(size + (size % 2), std::ios::cur);
        }
    }

    if (!got_fmt || !got_data) {
        std::cerr << "No fmt or data chunk found\n";
        return false;
    }
    if (header.audioFormat != 1 || header.numChannels != 1 || header.bitsPerSample != 16) {
        std::cerr << "Only PCM 16-bit mono is supported\n";
        return false;
    }

    rate = header.sampleRate;
    std::size_t numSamples = data_size / sizeof(int16_t);
    data.resize(numSamples);

    if (numSamples > 0) {
        file.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data_size));
        if (file.gcount() != static_cast<std::streamsize>(data_size)) {
            std::cerr << "File data is truncated or corrupted\n";
            return false;
        }
    }
    return true;
}

bool write_wav(const std::string& path, const std::vector<int16_t>& data, uint32_t rate) {
    std::ofstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Cannot open file for writing: " << path << "\n";
        return false;
    }

    WavHeader header{};
    set_tag(header.chunkId, "RIFF");
    set_tag(header.format, "WAVE");
    set_tag(header.subchunk1Id, "fmt ");
    set_tag(header.subchunk2Id, "data");
    header.subchunk1Size = 16;
    header.audioFormat = 1;
    header.numChannels = 1;
    header.sampleRate = rate;
    header.bitsPerSample = 16;
    header.blockAlign = header.numChannels * (header.bitsPerSample / 8);
    header.byteRate = rate * header.blockAlign;
    header.subchunk2Size = static_cast<uint32_t>(data.size() * sizeof(int16_t));
    header.chunkSize = 36 + header.subchunk2Size;

    file.write(reinterpret_cast<const char*>(&header), sizeof(WavHeader));
    if (!data.empty()) {
        file.write(reinterpret_cast<const char*>(data.data()),
                   static_cast<std::streamsize>(header.subchunk2Size));
    }
    return true;
}

void make_sine(std::vector<int16_t>& data, uint32_t rate, double freq, double seconds, double amp) {
    std::size_t n = static_cast<std::size_t>(rate * seconds);
    data.resize(n);
    for (std::size_t i = 0; i < n; i++) {
        double t = static_cast<double>(i) / static_cast<double>(rate);
        double value = 32767.0 * amp * std::sin(2.0 * PI * freq * t);
        data[i] = clamp16(static_cast<int>(value));
    }
}

void change_volume(std::vector<int16_t>& data, double k) {
    for (std::size_t i = 0; i < data.size(); i++) {
        data[i] = clamp16(static_cast<int>(data[i] * k));
    }
}

void apply_fade(std::vector<int16_t>& data, std::size_t fade_samples) {
    std::size_t n = data.size();
    std::size_t m = fade_samples;

    if (m > n / 2) {
        m = n / 2;
    }

    for (std::size_t i = 0; i < m; i++) {
        double k = static_cast<double>(i) / static_cast<double>(m);
        data[i] = clamp16(static_cast<int>(data[i] * k));
        data[n - 1 - i] = clamp16(static_cast<int>(data[n - 1 - i] * k));
    }
}