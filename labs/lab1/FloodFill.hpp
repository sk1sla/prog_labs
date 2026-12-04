#pragma once

#include "Canvas.hpp"
#include "Color.hpp"
#include "Point.hpp"
#include <stdexcept>

// Task 3: non-recursive flood fill with color tolerance.
// Colors are normalized [0..1], so epsilon is in [0..sqrt(3)] (~1.732).
class FloodFill {
public:
    FloodFill(Point seed, const Color& fill, float epsilon)
        : seed_(seed), fill_(fill), eps_(epsilon) {
        if (epsilon < 0.0f)
            throw std::invalid_argument("FloodFill: epsilon must be >= 0");
        if (epsilon > 1.7321f)
            throw std::invalid_argument("FloodFill: epsilon must be <= 1.732");
    }

    void apply(Canvas& canvas) const;

private:
    Point seed_;
    Color fill_;
    float eps_;
};