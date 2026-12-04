#pragma once

#include "Image.hpp"
#include <ostream>
#include <string>

// Exporter interface (Strategy)
class IPNMExporter {
public:
    virtual ~IPNMExporter() = default;
    virtual void write(const Image& image, std::ostream& out) const = 0;
};

class P3Exporter : public IPNMExporter {
public:
    void write(const Image& image, std::ostream& out) const override;
};

class P2Exporter : public IPNMExporter {
public:
    void write(const Image& image, std::ostream& out) const override;
};

// Convenience: save image to a file in PPM P3 or PGM P2 format
void export_image(const Image& image, const std::string& filename, bool use_pgm);