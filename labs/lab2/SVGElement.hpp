#pragma once
#include <string>
#include <sstream>

class SVGElement {
protected:
    std::string id;
    std::string css_class;
    std::string fill;
    std::string stroke;
    double stroke_width;
    double opacity;
    std::string transform;

public:
    SVGElement() : stroke_width(1.0), opacity(1.0), fill("none"), stroke("none") {}
    virtual ~SVGElement() = default;

    void setId(const std::string& v) { id = v; }
    void setClass(const std::string& v) { css_class = v; }
    void setFill(const std::string& v) { fill = v; }
    void setStroke(const std::string& v) { stroke = v; }
    void setStrokeWidth(double v) { stroke_width = v; }
    void setOpacity(double v) { opacity = v; }
    void setTransform(const std::string& v) { transform = v; }

    virtual std::string render(size_t indent = 0) const = 0;

protected:
    std::string indentStr(size_t indent) const {
        return std::string(indent, ' ');
    }

    std::string attrs() const {
        std::ostringstream oss;
        if (!id.empty()) oss << " id=\"" << id << "\"";
        if (!css_class.empty()) oss << " class=\"" << css_class << "\"";
        if (!fill.empty()) oss << " fill=\"" << fill << "\"";
        if (!stroke.empty()) oss << " stroke=\"" << stroke << "\"";
        oss << " stroke-width=\"" << stroke_width << "\"";
        oss << " opacity=\"" << opacity << "\"";
        if (!transform.empty()) oss << " transform=\"" << transform << "\"";
        return oss.str();
    }
};