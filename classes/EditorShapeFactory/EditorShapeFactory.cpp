
#include "EditorShapeFactory.h"

#include "classes/CCircle/CCircle.h"
#include "classes/Ellipse/Ellipse.h"
#include "classes/Line/Line.h"
#include "classes/Rectangle/Rectangle.h"
#include "classes/Square/Square.h"
#include "classes/Triangle/Triangle.h"

EditorShapeFactory::EditorShapeFactory(std::vector<float>& sizes, Point& center): sizes(sizes), center(center) {}

PrimitiveShape *EditorShapeFactory::createShape(std::string &type) {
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

    return nullptr;
}
