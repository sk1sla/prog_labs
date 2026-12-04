#pragma once

#include "Color.hpp"
#include <vector>
#include <stdexcept>
#include <cstddef>

class Image {
private:
    int w_{0};
    int h_{0};
    std::vector<Color> pixels_;

public:
    Image() = default;
    Image(int w, int h, Color background = Color());

    int width()  const { return w_; }
    int height() const { return h_; }

    // Safe access with bounds checking
    Color get(int x, int y) const {
        if (x < 0 || y < 0 || x >= w_ || y >= h_)
            throw std::out_of_range("Image::get: pixel coordinates out of range");
        return pixels_[static_cast<size_t>(y) * static_cast<size_t>(w_) + static_cast<size_t>(x)];
    }

    void set(int x, int y, const Color& c) {
        if (x < 0 || y < 0 || x >= w_ || y >= h_)
            throw std::out_of_range("Image::set: pixel coordinates out of range");
        pixels_[static_cast<size_t>(y) * static_cast<size_t>(w_) + static_cast<size_t>(x)] = c;
    }

    void fill(const Color& c) { for (auto& p : pixels_) p = c; }

    // Clear the buffer with a background color
    void clear(const Color& c = Color()) { fill(c); }

    // Resize with strong exception guarantee:
    // if allocation throws, the current image stays valid
    void resize(int w, int h, const Color& bg = Color()) {
        if (w <= 0 || h <= 0)
            throw std::invalid_argument("Image::resize: width and height must be positive");
        std::vector<Color> tmp(static_cast<size_t>(w) * static_cast<size_t>(h), bg);
        pixels_.swap(tmp);
        w_ = w;
        h_ = h;
    }

    const std::vector<Color>& data() const { return pixels_; }

    // Raw data pointers
    Color* raw_data() { return pixels_.data(); }
    const Color* raw_data() const { return pixels_.data(); }
};