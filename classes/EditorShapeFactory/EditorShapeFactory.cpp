
#include "EditorShapeFactory.h"

#include "classes/CCircle/CCircle.h"
#include "classes/Ellipse/Ellipse.h"
#include "classes/Group/Group.h"
#include "classes/Line/Line.h"
#include "classes/Rectangle/Rectangle.h"
#include "classes/Square/Square.h"
#include "classes/Triangle/Triangle.h"

Shape *EditorShapeFactory::createShape(std::string &type, std::vector<float> sizes, Point& center) {
    if (type == "Circle") {
        return new CCircle(sizes[0], center);
    }

    if (type == "Square") {
        return new Square(sizes[0], center);
    }

    if (type == "Ellipse") {
        return new Ellipse(sizes[0], sizes[1], center);
    }

    if (type == "Line") {
        return new Line(sizes[0], center);
    }

    if (type == "Rectangle") {
        return new Rectangle(sizes[0], sizes[1], center);
    }

    if (type == "Triangle") {
        return new Triangle(sizes[0], center);
    }

    if (type == "Group") {
        return new Group();
    }

    return nullptr;
}

Shape *EditorShapeFactory::loadShape(std::string &type, std::istream &stream) {
    Shape* shape;
    Point baseCenter(0, 0);

    shape = createShape(type, {40, 80}, baseCenter);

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
