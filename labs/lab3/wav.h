#ifndef WAV_H
#define WAV_H

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

#pragma pack(push, 1)
struct WavHeader {
    char     chunkId[4];       // "RIFF"
    uint32_t chunkSize;        // file size - 8
    char     format[4];        // "WAVE"
    char     subchunk1Id[4];   // "fmt "
    uint32_t subchunk1Size;    // 16 for PCM
    uint16_t audioFormat;      // 1 = PCM
    uint16_t numChannels;      // 1 = mono
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;    // 16
    char     subchunk2Id[4];   // "data"
    uint32_t subchunk2Size;    // data size in bytes
};
#pragma pack(pop)

int16_t clamp_sample(int v);

bool read_wav(const std::string& path, std::vector<int16_t>& data, uint32_t& rate);
bool write_wav(const std::string& path, const std::vector<int16_t>& data, uint32_t rate);

// Task 1: harmonic sine tone
std::vector<int16_t> make_sine(double freq, double seconds, double amp, uint32_t rate);

// Task 2: volume with safe clipping
void change_volume(std::vector<int16_t>& data, double factor);

// Variant 2: linear fade in / fade out (independent lengths)
void apply_fade(std::vector<int16_t>& data, std::size_t in_samples, std::size_t out_samples);

// Number of samples sitting at the int16_t limits
std::size_t count_clipped(const std::vector<int16_t>& data);

#endif // WAV_H