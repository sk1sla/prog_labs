#pragma once
#include "SVGElement.hpp"
#include <sstream>

class Rect : public SVGElement {
private:
    double x, y, w, h, rx, ry;
public:
    Rect(double x, double y, double w, double h, double rx = 0, double ry = 0)
        : x(x), y(y), w(w), h(h), rx(rx), ry(ry) {}

    std::string render(size_t indent = 0) const override {
        std::ostringstream oss;
        oss << indentStr(indent) << "<rect x=\"" << x << "\" y=\"" << y << "\" width=\"" << w << "\" height=\"" << h << "\"";
        if (rx > 0 || ry > 0) oss << " rx=\"" << rx << "\" ry=\"" << ry << "\"";
        oss << attrs() << "/>\n";
        return oss.str();
    }
};

class Circle : public SVGElement {
private:
    double cx, cy, r;
public:
    Circle(double cx, double cy, double r) : cx(cx), cy(cy), r(r) {}

    std::string render(size_t indent = 0) const override {
        std::ostringstream oss;
        oss << indentStr(indent) << "<circle cx=\"" << cx << "\" cy=\"" << cy << "\" r=\"" << r << "\"" << attrs() << "/>\n";
        return oss.str();
    }
};

class Path : public SVGElement {
private:
    std::string d;
public:
    Path() = default;

    Path& moveTo(double x, double y) { d += " M " + std::to_string(x) + " " + std::to_string(y); return *this; }
    Path& lineTo(double x, double y) { d += " L " + std::to_string(x) + " " + std::to_string(y); return *this; }
    Path& cubicTo(double x1, double y1, double x2, double y2, double x3, double y3) {
        d += " C " + std::to_string(x1) + " " + std::to_string(y1) + ", "
             + std::to_string(x2) + " " + std::to_string(y2) + ", "
             + std::to_string(x3) + " " + std::to_string(y3); return *this;
    }
    Path& quadTo(double x1, double y1, double x2, double y2) {
        d += " Q " + std::to_string(x1) + " " + std::to_string(y1) + ", "
             + std::to_string(x2) + " " + std::to_string(y2); return *this;
    }
    Path& closePath() { d += " Z"; return *this; }

    std::string render(size_t indent = 0) const override {
        std::ostringstream oss;
        oss << indentStr(indent) << "<path d=\"" << (d.empty() ? "" : d.substr(1)) << "\"" << attrs() << "/>\n";
        return oss.str();
    }
};