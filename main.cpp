#include "canvas.hpp"
#include "fill.hpp"

constexpr int CANVAS_WIDTH = 800;
constexpr int CANVAS_HEIGHT = 450;

int main() {
    Canvas canvas(CANVAS_WIDTH, CANVAS_HEIGHT, 0, 0, 0);

    std::vector<Point> poligono1 = {
        {165, 380}, {185, 360}, {180, 330}, {207, 345}, {233, 330},
        {230, 360}, {250, 380}, {220, 385}, {205, 410}, {193, 383},
    };


    std::vector<Point> poligono2 = {
        {321, 335}, {288, 286}, {339, 251}, {374, 302},
    };


    std::vector<Point> poligono3 = {
        {377, 249}, {411, 197}, {436, 249},
    };


    std::vector<Point> poligono4 = {
        {413, 177}, {448, 159}, {502, 88}, {553, 53}, {535, 36}, {676, 37},
        {660, 52}, {750, 145}, {761, 179}, {672, 192}, {659, 214}, {615, 214},
        {632, 230}, {580, 230}, {597, 215}, {552, 214}, {517, 144}, {466, 180},
    };


    std::vector<Point> poligono5 = {
        {682, 175}, {708, 120}, {735, 148}, {739, 170},
    };


    Color yellow{255, 255, 0};
    Color blue{0, 0, 255};
    Color red{255, 0, 0};
    Color green{0, 255, 0};
    Color white{255, 255, 255};


    fill::fillPolygonWithHoles(canvas, poligono1, {}, yellow);
    fill::drawOutline(canvas, poligono1, white, 1);


    fill::fillPolygonWithHoles(canvas, poligono2, {}, blue);
    fill::drawOutline(canvas, poligono2, white, 1);


    fill::fillPolygonWithHoles(canvas, poligono3, {}, red);
    fill::drawOutline(canvas, poligono3, white, 1);


    fill::fillPolygonWithHoles(canvas, poligono4, {poligono5}, green);
    fill::drawOutline(canvas, poligono4, white, 1);
    fill::drawOutline(canvas, poligono5, white, 1);


    canvas.writeBMP("out.bmp");
    return 0;
}
