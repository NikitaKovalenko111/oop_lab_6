//
// Created by nikit on 11/27/2026.
//

#ifndef OOP_LAB_6_EDITORSHAPEFACTORY_H
#define OOP_LAB_6_EDITORSHAPEFACTORY_H
#include "core/PrimitiveShape/PrimitiveShape.h"
#include "classes/ShapeFactory/ShapeFactory.h"
#include "core/interfaces/ShapePlugin.h"


class EditorShapeFactory: public ShapeFactory {
private:
    std::map<std::string, ShapePlugin*> shapePlugins;
public:
    EditorShapeFactory() = default;

    void registerPlugin(ShapePlugin* plugin);

    std::vector<float> getDefaultSizes(const std::string& type);

    Shape* createShape(std::string& type, std::vector<float> sizes, Point& center) override;
    Shape* loadShape(std::string &type, std::istream &stream) override;
};


#endif //OOP_LAB_6_EDITORSHAPEFACTORY_H
