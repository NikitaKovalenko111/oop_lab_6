
#include "EditorShapeFactory.h"
#include <istream>

#include "classes/Group/Group.h"

Shape* EditorShapeFactory::createShape(
    std::string& type,
    std::vector<float> sizes,
    Point& center
) {
    if (type == "Group") {
        return new Group();
    }

    auto it = shapePlugins.find(type);

    if (it == shapePlugins.end())
        return nullptr;

    return it->second->createShape(sizes, center);
}

void EditorShapeFactory::registerPlugin(ShapePlugin* plugin) {
    shapePlugins[plugin->getShapeName()] = plugin;
}

Shape *EditorShapeFactory::loadShape(std::string &type, std::istream &stream) {
    Shape* shape;
    Point baseCenter(0, 0);

    shape = createShape(type, getDefaultSizes(type), baseCenter);

    if (!shape) {
        stream.setstate(std::ios::failbit);
        return nullptr;
    }

    shape->load(stream, *this);

    if (stream.fail()) {
        delete shape;
        return nullptr;
    }

    return shape;
}

std::vector<float> EditorShapeFactory::getDefaultSizes(
    const std::string& type
) {
    auto it = shapePlugins.find(type);

    if (it != shapePlugins.end()) {
        return it->second->getDefaultSizes();
    }

    return {40, 80};
}
