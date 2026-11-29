#include "EllipsePlugin.h"
#include "Ellipse.h"

std::string EllipsePlugin::getShapeName() {
    return "Ellipse";
}

std::string EllipsePlugin::getShapeLabel() {
    return "Эллипс";
}

std::vector<float> EllipsePlugin::getDefaultSizes() {
    return {40, 80};
}

Shape* EllipsePlugin::createShape(
    std::vector<float> sizes,
    Point& center
) {
    if (sizes.empty())
        return nullptr;

    return new Ellipse(sizes[0], sizes[1], center);
}