#include "CirclePlugin.h"
#include "CCircle.h"

std::string CirclePlugin::getShapeName() {
    return "Circle";
}

std::vector<float> CirclePlugin::getDefaultSizes() {
    return {40};
}

Shape* CirclePlugin::createShape(
    std::vector<float> sizes,
    Point& center
) {
    if (sizes.empty())
        return nullptr;

    return new CCircle(sizes[0], center);
}