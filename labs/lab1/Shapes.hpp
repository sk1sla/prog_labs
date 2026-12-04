#pragma once

#include "IShape.hpp"
#include "Color.hpp"
#include "Point.hpp"
#include <vector>

class Canvas;

// Task 1: Rectangle
class Rectangle : public IShape {
public:
    Rectangle(float cx, float cy, int w, int h,
              Color outline, Color fill, int thickness, bool filled);
    void draw(Canvas& canvas) const override;

private:
    float cx_, cy_;
    int w_, h_;
    Color outline_, fill_;
    int thickness_;
    bool filled_;
};

// Task 1: Nested squares with color interpolation
class NestedSquares : public IShape {
public:
    NestedSquares(float cx, float cy, int size, int count, int step,
                  Color start, Color end, int thickness);
    void draw(Canvas& canvas) const override;

private:
    float cx_, cy_;
    int size_, count_, step_;
    Color start_, end_;
    int thickness_;
};

// Task 2: Line with Wu or thick Bresenham
class LineSegment : public IShape {
public:
    LineSegment(int x0, int y0, int x1, int y1,
                Color color, bool use_wu, int thickness = 1);
    void draw(Canvas& canvas) const override;
    void draw_wu(Canvas& canvas) const;
    void draw_thick_bresenham(Canvas& canvas) const;

private:
    int x0_, y0_, x1_, y1_;
    Color color_;
    bool use_wu_;
    int thickness_;
};

// Task 3: Closed polygon built from line segments
class Polygon : public IShape {
public:
    Polygon(std::vector<Point> points, Color outline, int thickness, bool use_wu);
    void draw(Canvas& canvas) const override;

private:
    std::vector<Point> pts_;
    Color outline_;
    int thickness_;
    bool use_wu_;
};