
#ifndef OOP_LAB_6_SHAPEFACTORY_H
#define OOP_LAB_6_SHAPEFACTORY_H
#include "classes/Shape/Shape.h"

class ShapeFactory {
public:
    ShapeFactory() = default;

    virtual Shape* createShape(std::string& type, std::vector<float> sizes, Point& center) = 0;
    virtual Shape* loadShape(std::string& type, std::istream& stream) = 0;

    virtual ~ShapeFactory() = default;
};


#endif //OOP_LAB_6_SHAPEFACTORY_H
