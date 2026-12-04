#include "SVGElement.hpp"
#include "Gradient.hpp"
#include "Shapes.hpp"
#include "Group.hpp"
#include "Builder.hpp"

#include <iostream>
#include <string>
#include <limits>
#include <sstream>

// Валидация цветовых форматов (HEX, rgb(), имена, url(#id))
bool isValidColor(const std::string& color) {
    if (color == "none" || color == "black" || color == "white" || 
        color == "red" || color == "green" || color == "blue" || color == "yellow") return true;
    if (color.length() == 4 && color[0] == '#') return true;
    if (color.length() == 7 && color[0] == '#') return true;
    if (color.rfind("rgb(", 0) == 0 && color.back() == ')') return true;
    if (color.rfind("url(#", 0) == 0 && color.back() == ')') return true;
    return false;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int val;
        if (std::cin >> val) return val;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "[Error] Invalid integer. Try again.\n";
    }
}

double readDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        double val;
        if (std::cin >> val) return val;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "[Error] Invalid number. Try again.\n";
    }
}

std::string readString(const std::string& prompt) {
    std::cout << prompt;
    std::string val;
    std::cin >> val;
    return val;
}

std::string readColor(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string val;
        std::cin >> val;
        if (isValidColor(val)) return val;
        std::cout << "[Error] Invalid color format. Use #RRGGBB, #RGB, named, rgb(), or url(#id).\n";
    }
}

void drawRectMenu() {
    std::cout << "--- Rectangle with affine transformations ---\n";
    int w = readInt("Canvas width: ");
    int h = readInt("Canvas height: ");
    int cx = readInt("Center cx: ");
    int cy = readInt("Center cy: ");
    int rw = readInt("Rect width: ");
    int rh = readInt("Rect height: ");
    double angle = readDouble("Rotation angle (deg): ");
    std::string fill = readColor("Fill color: ");
    std::string stroke = readColor("Stroke color: ");

    if (rw <= 0 || rh <= 0) throw std::invalid_argument("Width and height must be positive");

    double x = cx - rw / 2.0;
    double y = cy - rh / 2.0;

    auto rect = std::make_unique<Rect>(x, y, rw, rh);
    rect->setFill(fill);
    rect->setStroke(stroke);
    rect->setStrokeWidth(2.0);

    std::ostringstream trans;
    trans << "rotate(" << angle << ", " << cx << ", " << cy << ")";
    rect->setTransform(trans.str());

    SVGDocumentBuilder builder;
    builder.setCanvas(w, h, "0 0 " + std::to_string(w) + " " + std::to_string(h));
    builder.addElement(std::move(rect));

    std::string filename = readString("Output filename: ");
    builder.build(filename);
    std::cout << "[Info] Saved to " << filename << "\n";
}

void drawGroupMenu() {
    std::cout << "--- Hierarchical Group ---\n";
    int w = readInt("Canvas width: ");
    int h = readInt("Canvas height: ");
    int levels = readInt("Number of nesting levels (>= 2): ");
    if (levels < 2) levels = 2;

    SVGDocumentBuilder builder;
    builder.setCanvas(w, h, "0 0 " + std::to_string(w) + " " + std::to_string(h));

    auto root = std::make_unique<Group>();
    root->setTransform("translate(100, 100)");

    Group* current = root.get();
    for (int i = 0; i < levels; ++i) {
        auto circle = std::make_unique<Circle>(w / 2.0, h / 2.0, 50.0 - i * 10);
        circle->setFill("none");
        circle->setStroke("red");
        circle->setStrokeWidth(3.0);
        current->add(std::move(circle));

        if (i < levels - 1) {
            auto nextGroupPtr = std::make_unique<Group>();
            std::ostringstream trans;
            trans << "translate(20, 20) rotate(10)";
            nextGroupPtr->setTransform(trans.str());
            Group* rawNext = nextGroupPtr.get();
            current->add(std::move(nextGroupPtr));
            current = rawNext;
        }
    }
    builder.addElement(std::move(root));

    std::string filename = readString("Output filename: ");
    builder.build(filename);
    std::cout << "[Info] Saved to " << filename << "\n";
}

void drawPathMenu() {
    std::cout << "--- Bezier Path ---\n";
    int w = readInt("Canvas width: ");
    int h = readInt("Canvas height: ");
    int x0 = readInt("Start x0: ");
    int y0 = readInt("Start y0: ");
    int x1 = readInt("Control x1: ");
    int y1 = readInt("Control y1: ");
    int x2 = readInt("Control x2: ");
    int y2 = readInt("Control y2: ");
    int x3 = readInt("End x3: ");
    int y3 = readInt("End y3: ");
    std::string fill = readColor("Fill color: ");
    std::string stroke = readColor("Stroke color: ");

    auto path = std::make_unique<Path>();
    path->moveTo(x0, y0).cubicTo(x1, y1, x2, y2, x3, y3).closePath();
    path->setFill(fill);
    path->setStroke(stroke);
    path->setStrokeWidth(2.0);

    SVGDocumentBuilder builder;
    builder.setCanvas(w, h, "0 0 " + std::to_string(w) + " " + std::to_string(h));
    builder.addElement(std::move(path));

    std::string filename = readString("Output filename: ");
    builder.build(filename);
    std::cout << "[Info] Saved to " << filename << "\n";
}

void drawVariant1Menu() {
    std::cout << "--- Variant 1: Multi-layer Linear Gradient & Bezier ---\n";
    int w = readInt("Canvas width: ");
    int h = readInt("Canvas height: ");
    std::string gradId = readString("Gradient ID: ");

    int dir = readInt("Direction (1 - horizontal, 2 - vertical, 3 - diagonal): ");
    std::string x1 = "0%", y1 = "0%", x2 = "100%", y2 = "0%";
    if (dir == 1) { x2 = "100%"; y2 = "0%"; }
    else if (dir == 2) { x2 = "0%"; y2 = "100%"; }
    else { x2 = "100%"; y2 = "100%"; }

    LinearGradient grad(gradId);
    grad.setCoordinates(x1, y1, x2, y2);

    int stopsCount = readInt("Number of stops (min 3): ");
    if (stopsCount < 3) stopsCount = 3;
    for (int i = 0; i < stopsCount; ++i) {
        double offset = readDouble("Offset (0.0 - 1.0): ");
        std::string color = readColor("Color: ");
        grad.addStop(offset, color, 1.0);
    }

    double a = readDouble("Matrix a: ");
    double b = readDouble("Matrix b: ");
    double c = readDouble("Matrix c: ");
    double d = readDouble("Matrix d: ");
    double e = readDouble("Matrix e: ");
    double f = readDouble("Matrix f: ");

    SVGDocumentBuilder builder;
    builder.setCanvas(w, h, "0 0 " + std::to_string(w) + " " + std::to_string(h));
    builder.addGradient(grad);

    auto group = std::make_unique<Group>();
    std::ostringstream trans;
    trans << "matrix(" << a << ", " << b << ", " << c << ", " << d << ", " << e << ", " << f << ")";
    group->setTransform(trans.str());

    auto path1 = std::make_unique<Path>();
    path1->moveTo(100, 100).cubicTo(150, 50, 250, 50, 300, 100).cubicTo(350, 150, 250, 250, 100, 100).closePath();
    path1->setFill("url(#" + gradId + ")");
    path1->setStroke("#1E293B");
    path1->setStrokeWidth(2.5);
    group->add(std::move(path1));

    auto path2 = std::make_unique<Path>();
    path2->moveTo(150, 150).quadTo(200, 80, 250, 150).quadTo(200, 220, 150, 150).closePath();
    path2->setFill("url(#" + gradId + ")");
    path2->setStroke("#334155");
    path2->setStrokeWidth(1.5);
    path2->setOpacity(0.85);
    group->add(std::move(path2));

    auto path3 = std::make_unique<Path>();
    path3->moveTo(400, 200).cubicTo(450, 100, 550, 100, 600, 200).cubicTo(550, 300, 450, 300, 400, 200).closePath();
    path3->setFill("url(#" + gradId + ")");
    path3->setStroke("#1E293B");
    path3->setStrokeWidth(2.0);
    group->add(std::move(path3));

    builder.addElement(std::move(group));

    std::string filename = readString("Output filename: ");
    builder.build(filename);
    std::cout << "[Info] Saved to " << filename << "\n";
}

int main() {
    std::cout << "=== SVG Vector Graphics Generator (C++17) ===\n";
    while (true) {
        std::cout << "\n1. Transformed Rectangle (Rect)\n";
        std::cout << "2. Hierarchical Group (Composite)\n";
        std::cout << "3. Bezier Path (Path)\n";
        std::cout << "4. Variant 1: Multi-layer Linear Gradient & Bezier\n";
        std::cout << "0. Exit\n";

        int choice = readInt("Choose menu item: ");
        if (choice == 0) break;
        try {
            if (choice == 1) drawRectMenu();
            else if (choice == 2) drawGroupMenu();
            else if (choice == 3) drawPathMenu();
            else if (choice == 4) drawVariant1Menu();
            else std::cout << "[Error] Unknown menu item.\n";
        } catch (const std::exception& e) {
            std::cout << "[Error] " << e.what() << "\n";
        }
    }
    return 0;
}