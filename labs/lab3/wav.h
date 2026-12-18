#ifndef WAV_H
#define WAV_H

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

#pragma pack(push, 1)
struct WavHeader {
    char     chunkId[4];
    uint32_t chunkSize;
    char     format[4];
    char     subchunk1Id[4];
    uint32_t subchunk1Size;
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    char     subchunk2Id[4];
    uint32_t subchunk2Size;
};
#pragma pack(pop)

int16_t clamp16(int v);

bool read_wav(const std::string& path, std::vector<int16_t>& data, uint32_t& rate);
bool write_wav(const std::string& path, const std::vector<int16_t>& data, uint32_t rate);

void make_sine(std::vector<int16_t>& data, uint32_t rate, double freq, double seconds, double amp);
void change_volume(std::vector<int16_t>& data, double k);
void apply_fade(std::vector<int16_t>& data, std::size_t fade_samples);

#endif