#include "Variant1.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

MultiGradient::MultiGradient(std::vector<Color> stops, int direction)
    : stops_(stops), direction_(direction) {
    if (stops_.size() < 2)
        throw std::invalid_argument("MultiGradient: need at least 2 color stops");
    if (direction < 0 || direction > 3)
        throw std::invalid_argument("MultiGradient: direction must be 0..3");
}

// Pick the correct two colors and interpolate between them
static Color interpolate_stops(const std::vector<Color>& stops, float t) {
    if (stops.empty()) return Color(0.0f, 0.0f, 0.0f);
    if (stops.size() == 1) return stops[0];
    t = std::clamp(t, 0.0f, 1.0f);
    int n = static_cast<int>(stops.size());
    float segment = 1.0f / (n - 1);
    int i = static_cast<int>(t / segment);
    if (i >= n - 1) i = n - 2;
    float local = (t - i * segment) / segment;
    return stops[i].lerp(stops[i + 1], local);
}

void MultiGradient::draw(Canvas& canvas) const {
    int w = canvas.width();
    int h = canvas.height();
    if (w < 2 || h < 2)
        throw std::invalid_argument("MultiGradient: canvas too small");

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            float t = 0.0f;
            if (direction_ == 0) {
                t = static_cast<float>(x) / (w - 1);
            } else if (direction_ == 1) {
                t = static_cast<float>(y) / (h - 1);
            } else if (direction_ == 2) {
                t = static_cast<float>(x + y) / (w + h - 2);
            } else { // radial
                float cx = w / 2.0f;
                float cy = h / 2.0f;
                float d = std::sqrt((x - cx) * (x - cx) + (y - cy) * (y - cy));
                float max_d = std::sqrt(cx * cx + cy * cy);
                t = d / max_d;
            }
            canvas.set_pixel(x, y, interpolate_stops(stops_, t));
        }
    }
}

void ImageFilter::sepia(Canvas& canvas) {
    for (int y = 0; y < canvas.height(); ++y) {
        for (int x = 0; x < canvas.width(); ++x) {
            Color c = canvas.get_pixel(x, y);
            float nr = 0.393f * c.r + 0.769f * c.g + 0.189f * c.b;
            float ng = 0.349f * c.r + 0.686f * c.g + 0.168f * c.b;
            float nb = 0.272f * c.r + 0.534f * c.g + 0.131f * c.b;
            nr = std::clamp(nr, 0.0f, 1.0f);
            ng = std::clamp(ng, 0.0f, 1.0f);
            nb = std::clamp(nb, 0.0f, 1.0f);
            canvas.set_pixel(x, y, Color(nr, ng, nb, 1.0f));
        }
    }
}

void ImageFilter::invert(Canvas& canvas) {
    for (int y = 0; y < canvas.height(); ++y)
        for (int x = 0; x < canvas.width(); ++x) {
            Color c = canvas.get_pixel(x, y);
            canvas.set_pixel(x, y, Color(1.0f - c.r, 1.0f - c.g, 1.0f - c.b, 1.0f));
        }
}

void ImageFilter::grayscale(Canvas& canvas) {
    for (int y = 0; y < canvas.height(); ++y)
        for (int x = 0; x < canvas.width(); ++x) {
            Color c = canvas.get_pixel(x, y);
            float g = 0.299f * c.r + 0.587f * c.g + 0.114f * c.b;
            canvas.set_pixel(x, y, Color(g, g, g, 1.0f));
        }
}

void ImageFilter::contrast(Canvas& canvas, float factor) {
    if (!std::isfinite(factor) || factor < 0.0f)
        throw std::invalid_argument("contrast: factor must be a finite number >= 0");
    for (int y = 0; y < canvas.height(); ++y)
        for (int x = 0; x < canvas.width(); ++x) {
            Color c = canvas.get_pixel(x, y);
            float nr = std::clamp((c.r - 0.5f) * factor + 0.5f, 0.0f, 1.0f);
            float ng = std::clamp((c.g - 0.5f) * factor + 0.5f, 0.0f, 1.0f);
            float nb = std::clamp((c.b - 0.5f) * factor + 0.5f, 0.0f, 1.0f);
            canvas.set_pixel(x, y, Color(nr, ng, nb, 1.0f));
        }
}