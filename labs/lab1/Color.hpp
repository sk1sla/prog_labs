#pragma once

#include <cstdint>
#include <cmath>
#include <algorithm>

// Convert float [0..1] to byte [0..255] with rounding and clamping
inline uint8_t float_to_byte(float v) {
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    return static_cast<uint8_t>(std::round(v * 255.0f));
}

struct Color {
    float r{0.0f};
    float g{0.0f};
    float b{0.0f};
    float a{1.0f};

    Color() = default;
    Color(float r_, float g_, float b_, float a_ = 1.0f)
        : r(r_), g(g_), b(b_), a(a_) {}

    // Create color from bytes (0..255)
    static Color from_bytes(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255) {
        return Color(red / 255.0f, green / 255.0f, blue / 255.0f, alpha / 255.0f);
    }

    uint8_t to_r() const { return float_to_byte(r); }
    uint8_t to_g() const { return float_to_byte(g); }
    uint8_t to_b() const { return float_to_byte(b); }
    uint8_t to_a() const { return float_to_byte(a); }

    // Luminance formula from the lab description
    uint8_t to_grayscale() const {
        return float_to_byte(0.299f * r + 0.587f * g + 0.114f * b);
    }

    // Linear interpolation from *this to target
    Color lerp(const Color& target, float t) const {
        t = std::clamp(t, 0.0f, 1.0f);
        return Color(
            r + (target.r - r) * t,
            g + (target.g - g) * t,
            b + (target.b - b) * t,
            a + (target.a - a) * t
        );
    }

    // Alpha-composite: put "src" on top of "this"
    Color blend(const Color& src) const {
        float sa = src.a;
        float da = a * (1.0f - sa);
        float out_a = sa + da;
        if (out_a <= 0.0001f) return Color(0.0f, 0.0f, 0.0f, 0.0f);
        return Color(
            (src.r * sa + r * da) / out_a,
            (src.g * sa + g * da) / out_a,
            (src.b * sa + b * da) / out_a,
            out_a
        );
    }

    // Arithmetic operators (lab requirement 3.3.1)
    Color operator+(const Color& o) const { return Color(r + o.r, g + o.g, b + o.b, a + o.a); }
    Color operator-(const Color& o) const { return Color(r - o.r, g - o.g, b - o.b, a - o.a); }
    Color operator*(float k)        const { return Color(r * k, g * k, b * k, a * k); }
};