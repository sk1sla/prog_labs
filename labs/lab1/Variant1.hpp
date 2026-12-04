#pragma once

#include "Canvas.hpp"
#include "Color.hpp"
#include "IShape.hpp"
#include <vector>

// Variant 1: multi-point RGB gradient.
// direction: 0=horizontal, 1=vertical, 2=diagonal, 3=radial
class MultiGradient : public IShape {
public:
    MultiGradient(std::vector<Color> stops, int direction);
    void draw(Canvas& canvas) const override;

private:
    std::vector<Color> stops_;
    int direction_;
};

// Variant 1: color matrix / channel filters
class ImageFilter {
public:
    static void sepia(Canvas& canvas);
    static void invert(Canvas& canvas);
    static void grayscale(Canvas& canvas);
    static void contrast(Canvas& canvas, float factor);
};
