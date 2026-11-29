#include "TrianglePlugin.h"
#include "Triangle.h"

std::string TrianglePlugin::getShapeName() {
    return "Triangle";
}

std::string TrianglePlugin::getShapeLabel() {
    return "Треугольник";
}

std::vector<float> TrianglePlugin::getDefaultSizes() {
    return {40};
}

Shape* TrianglePlugin::createShape(
    std::vector<float> sizes,
    Point& center
) {
    if (sizes.empty())
        return nullptr;

    return new Triangle(sizes[0], center);
}