#pragma once
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#include <stdexcept>

class Canvas {
public:
    Canvas(int width, int height, uint8_t bgR, uint8_t bgG, uint8_t bgB)
        : width_(width), height_(height), pixels_(width * height * 3) {
        for (size_t i = 0; i < pixels_.size(); i += 3) {
            pixels_[i]     = bgR;
            pixels_[i + 1] = bgG;
            pixels_[i + 2] = bgB;
        }
    }

    int width() const { return width_; }
    int height() const { return height_; }

    void setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
        if (x < 0 || y < 0 || x >= width_ || y >= height_) return;
        size_t idx = (static_cast<size_t>(y) * width_ + x) * 3;
        pixels_[idx]     = r;
        pixels_[idx + 1] = g;
        pixels_[idx + 2] = b;
    }

    void writeBMP(const std::string& path) const {
        FILE* f = std::fopen(path.c_str(), "wb");
        if (!f) throw std::runtime_error("No se pudo abrir " + path + " para escritura");

        int rowUnpadded = width_ * 3;
        int padding = (4 - (rowUnpadded % 4)) % 4;
        int rowSize = rowUnpadded + padding;
        uint32_t pixelArraySize = static_cast<uint32_t>(rowSize) * height_;
        uint32_t fileSize = 54 + pixelArraySize;

        uint8_t header[54] = {0};
        header[0] = 'B';
        header[1] = 'M';
        putU32(header + 2, fileSize);
        putU32(header + 10, 54);
        putU32(header + 14, 40);
        putI32(header + 18, width_);
        putI32(header + 22, height_);
        putU16(header + 26, 1);
        putU16(header + 28, 24);
        putU32(header + 34, pixelArraySize);
        putI32(header + 38, 2835);
        putI32(header + 42, 2835);

        std::fwrite(header, 1, sizeof(header), f);

        std::vector<uint8_t> row(rowSize, 0);
        // BMP guarda las filas de abajo hacia arriba.
        for (int y = height_ - 1; y >= 0; --y) {
            for (int x = 0; x < width_; ++x) {
                size_t idx = (static_cast<size_t>(y) * width_ + x) * 3;
                // BMP almacena B,G,R
                row[x * 3 + 0] = pixels_[idx + 2];
                row[x * 3 + 1] = pixels_[idx + 1];
                row[x * 3 + 2] = pixels_[idx + 0];
            }
            std::fwrite(row.data(), 1, row.size(), f);
        }

        std::fclose(f);
    }

private:
    static void putU32(uint8_t* buf, uint32_t v) {
        buf[0] = v & 0xFF; buf[1] = (v >> 8) & 0xFF;
        buf[2] = (v >> 16) & 0xFF; buf[3] = (v >> 24) & 0xFF;
    }
    static void putI32(uint8_t* buf, int32_t v) { putU32(buf, static_cast<uint32_t>(v)); }
    static void putU16(uint8_t* buf, uint16_t v) { buf[0] = v & 0xFF; buf[1] = (v >> 8) & 0xFF; }

    int width_, height_;
    std::vector<uint8_t> pixels_;
};
