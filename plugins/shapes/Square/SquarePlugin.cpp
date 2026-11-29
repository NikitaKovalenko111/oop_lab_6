#include "SquarePlugin.h"
#include "Square.h"

std::string SquarePlugin::getShapeName() {
    return "Line";
}

std::vector<float> SquarePlugin::getDefaultSizes() {
    return {40};
}

Shape* SquarePlugin::createShape(
    std::vector<float> sizes,
    Point& center
) {
    if (sizes.empty())
        return nullptr;

    return new Square(sizes[0], center);
}