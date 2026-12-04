#pragma once
#include "SVGElement.hpp"
#include <vector>
#include <memory>
#include <sstream>

class Group : public SVGElement {
private:
    std::vector<std::unique_ptr<SVGElement>> children;
public:
    Group() = default;

    void add(std::unique_ptr<SVGElement> elem) {
        children.push_back(std::move(elem));
    }

    std::string render(size_t indent = 0) const override {
        std::ostringstream oss;
        oss << indentStr(indent) << "<g" << attrs() << ">\n";
        for (const auto& child : children) {
            oss << child->render(indent + 2);
        }
        oss << indentStr(indent) << "</g>\n";
        return oss.str();
    }
};