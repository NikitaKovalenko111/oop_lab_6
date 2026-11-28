//
// Created by nikit on 11/27/2026.
//

#ifndef OOP_LAB_6_EDITORSHAPEFACTORY_H
#define OOP_LAB_6_EDITORSHAPEFACTORY_H
#include "classes/PrimitiveShape/PrimitiveShape.h"
#include "classes/ShapeFactory/ShapeFactory.h"


class EditorShapeFactory: public ShapeFactory {
public:
    EditorShapeFactory() = default;

    Shape* createShape(std::string& type, std::vector<float> sizes, Point& center) override;
    Shape* loadShape(std::string &type, std::istringstream &stream) override;
};


#endif //OOP_LAB_6_EDITORSHAPEFACTORY_H
