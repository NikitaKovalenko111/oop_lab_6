#include "RectanglePlugin.h"
#include "Rectangle.h"

std::string RectanglePlugin::getShapeName() {
    return "Line";
}

std::vector<float> RectanglePlugin::getDefaultSizes() {
    return {40};
}

Shape* RectanglePlugin::createShape(
    std::vector<float> sizes,
    Point& center
) {
    if (sizes.empty())
        return nullptr;

    return new Rectangle(sizes[0], sizes[1], center);
}