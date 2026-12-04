#include "Exporter.hpp"
#include <fstream>
#include <stdexcept>

// P3 - ASCII RGB, lines are kept under 70 characters
void P3Exporter::write(const Image& image, std::ostream& out) const {
    out << "P3\n" << image.width() << " " << image.height() << "\n255\n";
    int col = 0;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            Color c = image.get(x, y);
            out << int(c.to_r()) << " "
                << int(c.to_g()) << " "
                << int(c.to_b()) << " ";
            col += 12;                      // max "255 255 255 " = 12 chars
            if (col >= 60) { out << "\n"; col = 0; }
        }
    }
    out << "\n";
}

// P2 - ASCII grayscale, lines are kept under 70 characters
void P2Exporter::write(const Image& image, std::ostream& out) const {
    out << "P2\n" << image.width() << " " << image.height() << "\n255\n";
    int col = 0;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            Color c = image.get(x, y);
            out << int(c.to_grayscale()) << " ";
            col += 4;                       // max "255 " = 4 chars
            if (col >= 60) { out << "\n"; col = 0; }
        }
    }
    out << "\n";
}

void export_image(const Image& image, const std::string& filename, bool use_pgm) {
    if (image.width() <= 0 || image.height() <= 0)
        throw std::invalid_argument("export_image: image is empty");
    if (filename.empty())
        throw std::invalid_argument("export_image: filename must not be empty");

    std::ofstream out(filename);
    if (!out)
        throw std::runtime_error("Cannot open file for writing: " + filename);

    if (use_pgm) {
        P2Exporter exp;
        exp.write(image, out);
    } else {
        P3Exporter exp;
        exp.write(image, out);
    }

    if (!out)
        throw std::runtime_error("Write failed: " + filename);
}