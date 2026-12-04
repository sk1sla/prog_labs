#include "Color.hpp"
#include "Image.hpp"
#include "Canvas.hpp"
#include "Point.hpp"
#include "Shapes.hpp"
#include "FloodFill.hpp"
#include "Exporter.hpp"
#include "Variant1.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <limits>
#include <stdexcept>

// ---------- input helpers ----------

static int read_int(const std::string& prompt) {
    std::cout << prompt << std::flush;
    int v;
    if (!(std::cin >> v)) {
        if (std::cin.eof())
            throw std::runtime_error("Unexpected end of input");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw std::invalid_argument("Expected an integer");
    }
    return v;
}

static float read_float(const std::string& prompt) {
    std::cout << prompt << std::flush;
    float v;
    if (!(std::cin >> v)) {
        if (std::cin.eof())
            throw std::runtime_error("Unexpected end of input");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw std::invalid_argument("Expected a number");
    }
    return v;
}

static Color read_color(const std::string& title) {
    std::cout << title << "\n";
    int r = read_int("  R (0..255): ");
    int g = read_int("  G (0..255): ");
    int b = read_int("  B (0..255): ");
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
        throw std::invalid_argument("Color components must be in 0..255");
    return Color::from_bytes(static_cast<uint8_t>(r),
                             static_cast<uint8_t>(g),
                             static_cast<uint8_t>(b));
}

static std::string read_filename() {
    std::cout << "Output filename: " << std::flush;
    std::string name;
    if (!(std::cin >> name))
        throw std::runtime_error("Failed to read filename");
    return name;
}

static bool read_is_pgm() {
    int fmt = read_int("Format (1 - PPM P3, 2 - PGM P2): ");
    if (fmt != 1 && fmt != 2)
        throw std::invalid_argument("Format must be 1 or 2");
    return fmt == 2;
}

// ---------- menu handlers ----------

static void do_rectangle() {
    std::cout << "--- Rectangle and Nested Squares ---\n";
    int w = read_int("Canvas width: ");
    int h = read_int("Canvas height: ");
    if (w <= 0 || h <= 0)
        throw std::invalid_argument("Canvas size must be positive");

    Color bg = read_color("Background color:");
    Image img(w, h, bg);
    Canvas canvas(img);

    float cx = read_float("Rectangle center x: ");
    float cy = read_float("Rectangle center y: ");
    int rw = read_int("Rectangle width: ");
    int rh = read_int("Rectangle height: ");
    Color outline = read_color("Outline color:");
    Color fill    = read_color("Fill color:");
    int thickness = read_int("Line thickness: ");
    int filled    = read_int("Filled? (1 - yes, 0 - no): ");

    // Polymorphic composition of shapes
    std::vector<std::unique_ptr<IShape>> shapes;
    shapes.push_back(std::make_unique<Rectangle>(cx, cy, rw, rh, outline, fill,
                                                 thickness, filled != 0));

    int do_nested = read_int("Add nested squares? (1 - yes, 0 - no): ");
    if (do_nested != 0) {
        int size  = read_int("Nested base size: ");
        int count = read_int("Count: ");
        int step  = read_int("Step: ");
        Color c1  = read_color("Start color:");
        Color c2  = read_color("End color:");
        shapes.push_back(std::make_unique<NestedSquares>(cx, cy, size, count, step,
                                                         c1, c2, thickness));
    }

    for (const auto& s : shapes) s->draw(canvas);
    std::cout << "[Success] Objects composed and drawn.\n";

    bool pgm = read_is_pgm();
    std::string name = read_filename();
    export_image(img, name, pgm);
    std::cout << "[Info] Saved to " << name << " (" << w << "x" << h << ")\n";
}

static void do_line() {
    std::cout << "--- Line: Wu / Thick Bresenham ---\n";
    int w = read_int("Canvas width: ");
    int h = read_int("Canvas height: ");
    if (w <= 0 || h <= 0)
        throw std::invalid_argument("Canvas size must be positive");

    Color bg = read_color("Background color:");
    Image img(w, h, bg);
    Canvas canvas(img);

    int x0 = read_int("Point A x: ");
    int y0 = read_int("Point A y: ");
    int x1 = read_int("Point B x: ");
    int y1 = read_int("Point B y: ");

    int algo = read_int("Algorithm (1 - Wu [anti-aliased], 2 - Thick Bresenham): ");
    if (algo != 1 && algo != 2)
        throw std::invalid_argument("Algorithm must be 1 or 2");
    canvas.set_antialiasing(algo == 1);

    Color line_color = read_color("Line color:");
    int thickness = 1;
    if (algo == 2) {
        thickness = read_int("Thickness: ");
        if (thickness < 1)
            throw std::invalid_argument("Thickness must be >= 1");
    }

    LineSegment line(x0, y0, x1, y1, line_color, algo == 1, thickness);
    line.draw(canvas);
    std::cout << "[Success] Line drawn.\n";

    bool pgm = read_is_pgm();
    std::string name = read_filename();
    export_image(img, name, pgm);
    std::cout << "[Info] Saved to " << name << "\n";
}

static void do_flood_fill() {
    std::cout << "--- Flood Fill ---\n";
    int w = read_int("Canvas width: ");
    int h = read_int("Canvas height: ");
    if (w <= 0 || h <= 0)
        throw std::invalid_argument("Canvas size must be positive");

    Color bg = read_color("Background color:");
    Image img(w, h, bg);
    Canvas canvas(img);

    Color border = read_color("Border color:");
    int thickness = read_int("Border thickness: ");
    if (thickness < 1)
        throw std::invalid_argument("Thickness must be >= 1");

    int shape = read_int("Border shape (1 - rectangle, 2 - polygon): ");
    if (shape == 1) {
        int rw = read_int("Border rectangle width: ");
        int rh = read_int("Border rectangle height: ");
        Rectangle(w / 2.0f, h / 2.0f, rw, rh, border, border, thickness, false).draw(canvas);
    } else if (shape == 2) {
        int n = read_int("Vertex count (>= 3): ");
        if (n < 3)
            throw std::invalid_argument("Need at least 3 vertices");
        std::vector<Point> pts;
        for (int i = 0; i < n; ++i) {
            int px = read_int("  vertex x: ");
            int py = read_int("  vertex y: ");
            pts.push_back(Point{px, py});
        }
        Polygon(pts, border, thickness, false).draw(canvas);
    } else {
        throw std::invalid_argument("Shape must be 1 or 2");
    }

    std::cout << "[Hint] Seed point must be inside the closed border.\n";
    int sx = read_int("Seed point x: ");
    int sy = read_int("Seed point y: ");
    Color fill = read_color("Fill color:");
    float eps = read_float("Epsilon (0..1.73, e.g. 0.1): ");

    FloodFill(Point{sx, sy}, fill, eps).apply(canvas);
    std::cout << "[Success] Area filled.\n";

    bool pgm = read_is_pgm();
    std::string name = read_filename();
    export_image(img, name, pgm);
    std::cout << "[Info] Saved to " << name << "\n";
}

static void do_variant1() {
    std::cout << "--- Variant 1: Multi-point gradient + filters ---\n";
    int w = read_int("Canvas width: ");
    int h = read_int("Canvas height: ");
    if (w <= 0 || h <= 0)
        throw std::invalid_argument("Canvas size must be positive");
    if (w < 2 || h < 2)
        throw std::invalid_argument("Canvas too small for a gradient");

    Image img(w, h, Color(0.0f, 0.0f, 0.0f));
    Canvas canvas(img);

    int k = read_int("Number of color stops (>= 2): ");
    if (k < 2)
        throw std::invalid_argument("Need at least 2 color stops");
    if (k > 256)
        throw std::invalid_argument("Too many color stops");

    std::vector<Color> stops;
    stops.reserve(static_cast<size_t>(k));
    for (int i = 0; i < k; ++i) {
        std::string title = "Stop " + std::to_string(i) + " color:";
        stops.push_back(read_color(title));
    }

    std::cout << "Direction: 0=horizontal, 1=vertical, 2=diagonal, 3=radial\n";
    int dir = read_int("Direction: ");

    MultiGradient gradient(stops, dir);
    gradient.draw(canvas);

    std::cout << "Filter: 0=none, 1=sepia, 2=invert, 3=grayscale, 4=contrast\n";
    int filter = read_int("Filter: ");
    if (filter == 1)      ImageFilter::sepia(canvas);
    else if (filter == 2) ImageFilter::invert(canvas);
    else if (filter == 3) ImageFilter::grayscale(canvas);
    else if (filter == 4) {
        float factor = read_float("Contrast factor (e.g. 1.5): ");
        ImageFilter::contrast(canvas, factor);
    } else if (filter != 0) {
        throw std::invalid_argument("Filter must be 0..4");
    }
    std::cout << "[Success] Gradient generated.\n";

    bool pgm = read_is_pgm();
    std::string name = read_filename();
    export_image(img, name, pgm);
    std::cout << "[Info] Saved to " << name << "\n";
}

// ---------- main loop ----------

int main() {
    std::cout << "=== Netpbm Graphics Generator (C++17 Engine) ===\n";
    while (true) {
        std::cout << "\n";
        std::cout << "1. Rectangle and nested squares\n";
        std::cout << "2. Line: Wu (anti-aliased) / Thick Bresenham\n";
        std::cout << "3. Flood Fill (rectangle / polygon)\n";
        std::cout << "4. Variant 1: Multi-point gradient + filters\n";
        std::cout << "0. Exit\n";

        try {
            int choice = read_int("Choose menu item: ");
            if (choice == 0) {
                std::cout << "Exiting...\n";
                break;
            }
            switch (choice) {
                case 1: do_rectangle();  break;
                case 2: do_line();       break;
                case 3: do_flood_fill(); break;
                case 4: do_variant1();   break;
                default:
                    std::cout << "[Error] Unknown menu item.\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "[Error] " << e.what() << "\n";
            if (std::cin.eof()) {
                std::cout << "End of input detected. Exiting.\n";
                break;
            }
        }
    }
    std::cout << "Program finished.\n";
    return 0;
}