#include "wav.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>

static const double PI = 3.14159265358979323846;

int16_t clamp_sample(int v) {
    return static_cast<int16_t>(std::clamp(v, -32768, 32767));
}

bool read_wav(const std::string& path, std::vector<int16_t>& data, uint32_t& rate) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: cannot open input file: " << path << std::endl;
        return false;
    }

    WavHeader header;
    file.read(reinterpret_cast<char*>(&header), sizeof(WavHeader));
    if (!file) {
        std::cerr << "Error: file is too short (no 44-byte header)" << std::endl;
        return false;
    }
    if (std::string(header.chunkId, 4) != "RIFF" ||
        std::string(header.format, 4) != "WAVE") {
        std::cerr << "Error: not a RIFF/WAVE file" << std::endl;
        return false;
    }
    if (header.audioFormat != 1 || header.numChannels != 1 || header.bitsPerSample != 16) {
        std::cerr << "Error: only 16-bit mono PCM WAV is supported" << std::endl;
        return false;
    }

    rate = header.sampleRate;
    std::size_t numSamples = header.subchunk2Size / sizeof(int16_t);
    data.resize(numSamples);
    file.read(reinterpret_cast<char*>(data.data()),
              static_cast<std::streamsize>(header.subchunk2Size));
    if (!file) {
        std::cerr << "Warning: data block is shorter than header claims" << std::endl;
    }
    return true;
}

bool write_wav(const std::string& path, const std::vector<int16_t>& data, uint32_t rate) {
    std::ofstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: cannot open output file: " << path << std::endl;
        return false;
    }

    WavHeader header;
    header.chunkId[0] = 'R'; header.chunkId[1] = 'I';
    header.chunkId[2] = 'F'; header.chunkId[3] = 'F';
    header.format[0] = 'W'; header.format[1] = 'A';
    header.format[2] = 'V'; header.format[3] = 'E';
    header.subchunk1Id[0] = 'f'; header.subchunk1Id[1] = 'm';
    header.subchunk1Id[2] = 't'; header.subchunk1Id[3] = ' ';
    header.subchunk1Size  = 16;
    header.audioFormat    = 1;
    header.numChannels    = 1;
    header.sampleRate     = rate;
    header.bitsPerSample  = 16;
    header.byteRate       = rate * header.numChannels * (header.bitsPerSample / 8);
    header.blockAlign     = header.numChannels * (header.bitsPerSample / 8);
    header.subchunk2Id[0] = 'd'; header.subchunk2Id[1] = 'a';
    header.subchunk2Id[2] = 't'; header.subchunk2Id[3] = 'a';
    header.subchunk2Size  = static_cast<uint32_t>(data.size() * sizeof(int16_t));
    header.chunkSize      = 36 + header.subchunk2Size;

    file.write(reinterpret_cast<const char*>(&header), sizeof(WavHeader));
    file.write(reinterpret_cast<const char*>(data.data()),
               static_cast<std::streamsize>(header.subchunk2Size));
    if (!file) {
        std::cerr << "Error: write failed: " << path << std::endl;
        return false;
    }
    return true;
}

std::vector<int16_t> make_sine(double freq, double seconds, double amp, uint32_t rate) {
    std::size_t n = static_cast<std::size_t>(rate * seconds);
    std::vector<int16_t> data(n);
    for (std::size_t i = 0; i < n; ++i) {
        double value = 32767.0 * amp *
                       std::sin(2.0 * PI * freq * static_cast<double>(i) / rate);
        data[i] = clamp_sample(static_cast<int>(value));
    }
    return data;
}

void change_volume(std::vector<int16_t>& data, double factor) {
    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = clamp_sample(static_cast<int>(data[i] * factor));
    }
}

void apply_fade(std::vector<int16_t>& data, std::size_t in_samples, std::size_t out_samples) {
    std::size_t n = data.size();
    if (n == 0) {
        return;
    }

    std::size_t limit = n / 2;
    if (in_samples > limit) {
        in_samples = limit;
    }
    if (out_samples > limit) {
        out_samples = limit;
    }

    for (std::size_t i = 0; i < in_samples; ++i) {
        double k = static_cast<double>(i) / static_cast<double>(in_samples);
        data[i] = clamp_sample(static_cast<int>(data[i] * k));
    }
    for (std::size_t i = 0; i < out_samples; ++i) {
        double k = static_cast<double>(i) / static_cast<double>(out_samples);
        data[n - 1 - i] = clamp_sample(static_cast<int>(data[n - 1 - i] * k));
    }
}

std::size_t count_clipped(const std::vector<int16_t>& data) {
    std::size_t count = 0;
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (data[i] == 32767 || data[i] == -32768) {
            ++count;
        }
    }
    return count;
}