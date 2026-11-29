#ifndef ELLIPSEPLUGIN_H
#define ELLIPSEPLUGIN_H

#include <QObject>
#include "core/interfaces/ShapePlugin.h"

class EllipsePlugin : public QObject, public ShapePlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID SHAPE_PLUGIN_IID)
    Q_INTERFACES(ShapePlugin)

public:
    std::string getShapeName() override;
    std::string getShapeLabel() override;

    std::vector<float> getDefaultSizes() override;

    Shape* createShape(
        std::vector<float> sizes,
        Point& center
    ) override;
};

#endif
