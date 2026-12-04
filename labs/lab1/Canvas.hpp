#pragma once

#include "Image.hpp"

// High-level drawing context over an Image.
class Canvas {
private:
    Image& image_;
    Color pen_{1.0f, 1.0f, 1.0f, 1.0f};
    bool antialiasing_{true};

public:
    explicit Canvas(Image& img) : image_(img) {}

    void set_pen_color(const Color& c) { pen_ = c; }
    const Color& pen_color() const { return pen_; }

    // Anti-aliasing context flag
    void set_antialiasing(bool on) { antialiasing_ = on; }
    bool antialiasing() const { return antialiasing_; }

    int width()  const { return image_.width(); }
    int height() const { return image_.height(); }
    Image& image() { return image_; }

    bool in_bounds(int x, int y) const {
        return x >= 0 && y >= 0 && x < image_.width() && y < image_.height();
    }

    Color get_pixel(int x, int y) const { return image_.get(x, y); }

    // Draw pixel, clipping out-of-bounds silently
    void set_pixel(int x, int y, const Color& c) {
        if (!in_bounds(x, y)) return;
        image_.set(x, y, c);
    }

    // Alpha blend a pixel on top of the existing one
    void blend_pixel(int x, int y, const Color& c, float alpha) {
        if (!in_bounds(x, y)) return;
        Color src = c;
        src.a *= alpha;
        Color dst = image_.get(x, y);
        image_.set(x, y, dst.blend(src));
    }

    void clear(const Color& c) { image_.fill(c); }
};