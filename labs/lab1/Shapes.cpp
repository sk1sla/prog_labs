#include "Shapes.hpp"
#include "Canvas.hpp"
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <utility>
#include <stdexcept>

// ---------- helpers ----------

// Safe float -> pixel coordinate conversion (no UB on huge/NaN input)
static int to_pixel_coord(float v) {
    if (!std::isfinite(v))
        throw std::invalid_argument("Coordinate is not a finite number");
    if (v >  1000000.0f) v =  1000000.0f;
    if (v < -1000000.0f) v = -1000000.0f;
    return static_cast<int>(std::round(v));
}

// Thick line: Bresenham sweep + perpendicular profile without gaps
static void draw_thick_line(Canvas& canvas, int x0, int y0, int x1, int y1,
                            int thickness, const Color& color) {
    double dx = static_cast<double>(x1 - x0);
    double dy = static_cast<double>(y1 - y0);
    double len = std::sqrt(dx * dx + dy * dy);
    double nx = 0.0, ny = 0.0;
    if (len > 0.0001) {
        nx = -dy / len;
        ny =  dx / len;
    }

    int x = x0;
    int y = y0;
    int adx = std::abs(x1 - x0);
    int ady = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = adx - ady;

    while (true) {
        // profile of exactly `thickness` samples, centered on the line
        int prev_px = 0, prev_py = 0;
        for (int t = 0; t < thickness; ++t) {
            double off = t - (thickness - 1) / 2.0;
            int px = x + static_cast<int>(std::floor(nx * off + 0.5));
            int py = y + static_cast<int>(std::floor(ny * off + 0.5));
            canvas.set_pixel(px, py, color);
            // close the profile (4-connected) so there are no holes at any angle
            if (t > 0 && px != prev_px && py != prev_py)
                canvas.set_pixel(px, prev_py, color);
            prev_px = px;
            prev_py = py;
        }

        if (x == x1 && y == y1) break;
        int e2 = 2 * err;
        if (e2 > -ady) { err -= ady; x += sx; }
        if (e2 <  adx) { err += adx; y += sy; }
    }
}

// Wu's anti-aliased line
static void draw_wu_line(Canvas& canvas, double x0, double y0,
                         double x1, double y1, const Color& color) {
    bool steep = std::abs(y1 - y0) > std::abs(x1 - x0);
    if (steep) { std::swap(x0, y0); std::swap(x1, y1); }
    if (x0 > x1) { std::swap(x0, x1); std::swap(y0, y1); }

    double dx = x1 - x0;
    double dy = y1 - y0;
    double gradient = (dx == 0.0) ? 1.0 : dy / dx;

    int x_start = static_cast<int>(std::round(x0));
    int x_end   = static_cast<int>(std::round(x1));
    double y = y0 + gradient * (x_start - x0);

    for (int x = x_start; x <= x_end; ++x) {
        double frac = y - std::floor(y);
        int yi = static_cast<int>(std::floor(y));
        if (steep) {
            canvas.blend_pixel(yi,     x, color, static_cast<float>(1.0 - frac));
            canvas.blend_pixel(yi + 1, x, color, static_cast<float>(frac));
        } else {
            canvas.blend_pixel(x, yi,     color, static_cast<float>(1.0 - frac));
            canvas.blend_pixel(x, yi + 1, color, static_cast<float>(frac));
        }
        y += gradient;
    }
}

// ---------- Rectangle ----------

Rectangle::Rectangle(float cx, float cy, int w, int h,
                     Color outline, Color fill, int thickness, bool filled)
    : cx_(cx), cy_(cy), w_(w), h_(h),
      outline_(outline), fill_(fill),
      thickness_(thickness), filled_(filled) {
    if (w <= 0 || h <= 0)
        throw std::invalid_argument("Rectangle: width and height must be positive");
    if (w > 1000000 || h > 1000000)
        throw std::invalid_argument("Rectangle: size is too large");
    if (thickness < 1)
        throw std::invalid_argument("Rectangle: thickness must be >= 1");
    if (thickness > 10000)
        throw std::invalid_argument("Rectangle: thickness is too large");
    if (!std::isfinite(cx) || !std::isfinite(cy))
        throw std::invalid_argument("Rectangle: center must be a finite number");
}

void Rectangle::draw(Canvas& canvas) const {
    int xmin = to_pixel_coord(cx_ - w_ / 2.0f);
    int ymin = to_pixel_coord(cy_ - h_ / 2.0f);
    int xmax = xmin + w_ - 1;
    int ymax = ymin + h_ - 1;

    if (filled_) {
        // clip the fill loops to the frame to avoid useless iterations
        int fx0 = std::max(xmin, 0);
        int fy0 = std::max(ymin, 0);
        int fx1 = std::min(xmax, canvas.width()  - 1);
        int fy1 = std::min(ymax, canvas.height() - 1);
        for (int y = fy0; y <= fy1; ++y)
            for (int x = fx0; x <= fx1; ++x)
                canvas.set_pixel(x, y, fill_);
    }

    int e = thickness_ / 2;  // extend edges so the corners have no notches
    draw_thick_line(canvas, xmin - e, ymin,     xmax + e, ymin,     thickness_, outline_);
    draw_thick_line(canvas, xmax,     ymin - e, xmax,     ymax + e, thickness_, outline_);
    draw_thick_line(canvas, xmax + e, ymax,     xmin - e, ymax,     thickness_, outline_);
    draw_thick_line(canvas, xmin,     ymax + e, xmin,     ymin - e, thickness_, outline_);
}

// ---------- NestedSquares ----------

NestedSquares::NestedSquares(float cx, float cy, int size, int count, int step,
                             Color start, Color end, int thickness)
    : cx_(cx), cy_(cy), size_(size), count_(count), step_(step),
      start_(start), end_(end), thickness_(thickness) {
    if (count <= 0)
        throw std::invalid_argument("NestedSquares: count must be >= 1");
    if (count > 10000)
        throw std::invalid_argument("NestedSquares: count is too large");
    if (step < 0)
        throw std::invalid_argument("NestedSquares: step must be >= 0");
    if (size > 1000000 || step > 1000000)
        throw std::invalid_argument("NestedSquares: size/step is too large");
}

void NestedSquares::draw(Canvas& canvas) const {
    for (int i = 0; i < count_; ++i) {
        long long s = static_cast<long long>(size_) - 2LL * i * step_;
        if (s <= 0) break;
        float t = (count_ > 1) ? static_cast<float>(i) / (count_ - 1) : 0.0f;
        Color c = start_.lerp(end_, t);
        Rectangle r(cx_, cy_, static_cast<int>(s), static_cast<int>(s),
                    c, c, thickness_, false);
        r.draw(canvas);
    }
}

// ---------- LineSegment ----------

LineSegment::LineSegment(int x0, int y0, int x1, int y1,
                         Color color, bool use_wu, int thickness)
    : x0_(x0), y0_(y0), x1_(x1), y1_(y1),
      color_(color), use_wu_(use_wu), thickness_(thickness) {
    if (thickness < 1)
        throw std::invalid_argument("LineSegment: thickness must be >= 1");
    if (thickness > 10000)
        throw std::invalid_argument("LineSegment: thickness is too large");
    if (std::abs(x0) > 1000000 || std::abs(y0) > 1000000 ||
        std::abs(x1) > 1000000 || std::abs(y1) > 1000000)
        throw std::invalid_argument("LineSegment: coordinates are too large");
}

void LineSegment::draw(Canvas& canvas) const {
    if (use_wu_ && canvas.antialiasing()) draw_wu(canvas);
    else                                  draw_thick_bresenham(canvas);
}

void LineSegment::draw_wu(Canvas& canvas) const {
    draw_wu_line(canvas, static_cast<double>(x0_), static_cast<double>(y0_),
                 static_cast<double>(x1_), static_cast<double>(y1_),
                 color_);
}

void LineSegment::draw_thick_bresenham(Canvas& canvas) const {
    draw_thick_line(canvas, x0_, y0_, x1_, y1_, thickness_, color_);
}

// ---------- Polygon ----------

Polygon::Polygon(std::vector<Point> points, Color outline, int thickness, bool use_wu)
    : pts_(points), outline_(outline), thickness_(thickness), use_wu_(use_wu) {
    if (pts_.size() < 3)
        throw std::invalid_argument("Polygon: need at least 3 vertices");
    if (pts_.size() > 1000)
        throw std::invalid_argument("Polygon: too many vertices");
    if (thickness < 1)
        throw std::invalid_argument("Polygon: thickness must be >= 1");
}

void Polygon::draw(Canvas& canvas) const {
    for (size_t i = 0; i < pts_.size(); ++i) {
        const Point& a = pts_[i];
        const Point& b = pts_[(i + 1) % pts_.size()];
        LineSegment(a.x, a.y, b.x, b.y, outline_, use_wu_, thickness_).draw(canvas);
    }
}