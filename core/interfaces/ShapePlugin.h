#ifndef SHAPEPLUGIN_H
#define SHAPEPLUGIN_H

#include <QtPlugin>
#include <vector>
#include <string>

#include "core/Shape/Shape.h"
#include "core/Point/Point.h"

class ShapePlugin {
public:
    virtual std::string getShapeName() = 0;
    virtual std::string getShapeLabel() = 0;

    virtual std::vector<float> getDefaultSizes() = 0;

    virtual Shape* createShape(
        std::vector<float> sizes,
        Point& center
    ) = 0;

    virtual ~ShapePlugin() = default;
};

#define SHAPE_PLUGIN_IID "oop.editor.ShapePlugin/1.0"

Q_DECLARE_INTERFACE(ShapePlugin, SHAPE_PLUGIN_IID)

#endif
