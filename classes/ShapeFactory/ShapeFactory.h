
#ifndef OOP_LAB_6_SHAPEFACTORY_H
#define OOP_LAB_6_SHAPEFACTORY_H


class ShapeFactory {
public:
    ShapeFactory() = default;

    virtual PrimitiveShape* createShape(std::string& type) = 0;

    virtual ~ShapeFactory() = default;
};


#endif //OOP_LAB_6_SHAPEFACTORY_H
