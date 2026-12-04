#pragma once
#include "SVGElement.hpp"
#include "Gradient.hpp"
#include <vector>
#include <memory>
#include <string>
#include <fstream>
#include <stdexcept>
#include <sstream>

class SVGDocumentBuilder {
private:
    int width;
    int height;
    std::string viewBox;
    std::vector<LinearGradient> gradients;
    std::vector<std::unique_ptr<SVGElement>> elements;

public:
    SVGDocumentBuilder() : width(800), height(600), viewBox("0 0 800 600") {}

    void setCanvas(int w, int h, const std::string& vb) {
        if (w <= 0 || h <= 0) throw std::invalid_argument("Canvas size must be positive");
        width = w; height = h; viewBox = vb;
    }

    void addGradient(const LinearGradient& grad) {
        gradients.push_back(grad);
    }

    void addElement(std::unique_ptr<SVGElement> elem) {
        elements.push_back(std::move(elem));
    }

    void build(const std::string& filename) {
        std::ofstream out(filename);
        if (!out) throw std::runtime_error("Cannot open file for writing: " + filename);

        out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
        out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width << "\" height=\"" << height << "\" viewBox=\"" << viewBox << "\">\n";

        if (!gradients.empty()) {
            out << "  <defs>\n";
            for (const auto& grad : gradients) {
                out << grad.render(4);
            }
            out << "  </defs>\n";
        }

        for (const auto& elem : elements) {
            out << elem->render(2);
        }

        out << "</svg>\n";
        out.close();
    }
};