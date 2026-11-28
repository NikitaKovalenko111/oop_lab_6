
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

Shape *EditorShapeFactory::loadShape(std::string &type, std::istringstream &stream) {
    Shape* shape;

    if (type == "Circle") {
        shape = new CCircle();
    }

    if (type == "Square") {
        shape = new Square(sizes[0], center);
    }

    if (type == "Ellipse") {
        shape = new Ellipse(sizes[0], sizes[1], center);
    }

    if (type == "Line") {
        shape = new Line(sizes[0], center);
    }

    if (type == "Rectangle") {
        shape = new Rectangle(sizes[0], sizes[1], center);
    }

    if (type == "Triangle") {
        shape = new Triangle(sizes[0], center);
    }

    if (type == "Group") {
        shape = new Group();
    }

    return nullptr;
}
