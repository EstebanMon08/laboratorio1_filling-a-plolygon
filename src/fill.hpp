#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include "canvas.hpp"

struct Point {
    double x, y;
};

struct Color {
    uint8_t r, g, b;
};

namespace fill {

struct Edge {
    double y0, y1, x0, x1;
};

inline void appendEdges(std::vector<Edge>& edges, const std::vector<Point>& poly) {
    size_t n = poly.size();
    for (size_t i = 0; i < n; ++i) {
        const Point& p0 = poly[i];
        const Point& p1 = poly[(i + 1) % n];
        if (p0.y != p1.y) {
            edges.push_back({p0.y, p1.y, p0.x, p1.x});
        }
    }
}


inline void fillPolygonWithHoles(Canvas& canvas,
                                  const std::vector<Point>& subject,
                                  const std::vector<std::vector<Point>>& holes,
                                  Color color) {
    std::vector<Edge> edges;
    appendEdges(edges, subject);
    for (const auto& hole : holes) {
        appendEdges(edges, hole);
    }

    double ymin = subject[0].y, ymax = subject[0].y;
    for (const auto& p : subject) {
        ymin = std::min(ymin, p.y);
        ymax = std::max(ymax, p.y);
    }

    int yStart = static_cast<int>(std::floor(ymin));
    int yEnd = static_cast<int>(std::ceil(ymax));

    std::vector<double> xs;
    for (int yInt = yStart; yInt <= yEnd; ++yInt) {
        double y = yInt + 0.5;
        xs.clear();

        for (const auto& e : edges) {
            double lo = std::min(e.y0, e.y1);
            double hi = std::max(e.y0, e.y1);
            if (y >= lo && y < hi) {
                double t = (y - e.y0) / (e.y1 - e.y0);
                xs.push_back(e.x0 + t * (e.x1 - e.x0));
            }
        }

        std::sort(xs.begin(), xs.end());

        for (size_t i = 0; i + 1 < xs.size(); i += 2) {
            int xa = static_cast<int>(std::lround(xs[i]));
            int xb = static_cast<int>(std::lround(xs[i + 1]));
            for (int x = xa; x <= xb; ++x) {
                canvas.setPixel(x, yInt, color.r, color.g, color.b);
            }
        }
    }
}


inline void drawLine(Canvas& canvas, Point p0, Point p1, Color color, int thickness) {
    int x0 = static_cast<int>(std::lround(p0.x));
    int y0 = static_cast<int>(std::lround(p0.y));
    int x1 = static_cast<int>(std::lround(p1.x));
    int y1 = static_cast<int>(std::lround(p1.y));

    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        for (int ty = -thickness; ty <= thickness; ++ty) {
            for (int tx = -thickness; tx <= thickness; ++tx) {
                canvas.setPixel(x0 + tx, y0 + ty, color.r, color.g, color.b);
            }
        }
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 < dx)  { err += dx; y0 += sy; }
    }
}


inline void drawOutline(Canvas& canvas, const std::vector<Point>& poly, Color color, int thickness) {
    size_t n = poly.size();
    for (size_t i = 0; i < n; ++i) {
        drawLine(canvas, poly[i], poly[(i + 1) % n], color, thickness);
    }
}
}
