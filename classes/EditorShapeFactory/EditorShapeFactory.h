//
// Created by nikit on 11/27/2026.
//

#ifndef OOP_LAB_6_EDITORSHAPEFACTORY_H
#define OOP_LAB_6_EDITORSHAPEFACTORY_H
#include "classes/PrimitiveShape/PrimitiveShape.h"
#include "classes/ShapeFactory/ShapeFactory.h"


class EditorShapeFactory: public ShapeFactory {
private:
    std::vector<float> sizes;
    Point center;
public:
    EditorShapeFactory(std::vector<float>& sizes, Point& center);

    PrimitiveShape* createShape(std::string& type) override;
};


#endif //OOP_LAB_6_EDITORSHAPEFACTORY_H
