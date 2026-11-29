#include "LinePlugin.h"
#include "Line.h"

std::string LinePlugin::getShapeName() {
    return "Line";
}

std::string LinePlugin::getShapeLabel() {
    return "Линия";
}

std::vector<float> LinePlugin::getDefaultSizes() {
    return {40};
}

Shape* LinePlugin::createShape(
    std::vector<float> sizes,
    Point& center
) {
    if (sizes.empty())
        return nullptr;

    return new Line(sizes[0], center);
}