#include "Image.hpp"

Image::Image(int w, int h, Color background) : w_(w), h_(h) {
    if (w <= 0 || h <= 0)
        throw std::invalid_argument("Image: width and height must be positive");
    pixels_.assign(static_cast<size_t>(w) * static_cast<size_t>(h), background);
}