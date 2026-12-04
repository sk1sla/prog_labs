#pragma once
#include <string>
#include <vector>
#include <sstream>

struct GradientStop {
    double offset;
    std::string color;
    double opacity;
};

class LinearGradient {
private:
    std::string id;
    std::string x1, y1, x2, y2;
    std::vector<GradientStop> stops;

public:
    LinearGradient(const std::string& id) : id(id), x1("0%"), y1("0%"), x2("100%"), y2("0%") {}

    void setCoordinates(const std::string& x1_, const std::string& y1_, const std::string& x2_, const std::string& y2_) {
        x1 = x1_; y1 = y1_; x2 = x2_; y2 = y2_;
    }

    void addStop(double offset, const std::string& color, double opacity) {
        stops.push_back({offset, color, opacity});
    }

    std::string render(size_t indent = 0) const {
        std::string ind(indent, ' ');
        std::ostringstream oss;
        oss << ind << "<linearGradient id=\"" << id << "\" x1=\"" << x1 << "\" y1=\"" << y1 << "\" x2=\"" << x2 << "\" y2=\"" << y2 << "\">\n";
        for (const auto& s : stops) {
            oss << ind << "  <stop offset=\"" << s.offset << "\" stop-color=\"" << s.color << "\" stop-opacity=\"" << s.opacity << "\"/>\n";
        }
        oss << ind << "</linearGradient>\n";
        return oss.str();
    }
};