#include "Group.h"

Group::Group(): Shape() {}

void Group::move(int dx, int dy) {
    for (auto& shape : shapes) {
        shape->move(dx, dy);
    }
}

void Group::changeColor(QColor color) {
    for (auto& shape : shapes) {
        shape->changeColor(color);
    }
}

std::string Group::getShapeName() {
    return "Group";
}

void Group::draw(QPainter &painter) {
    for (auto& shape : shapes) {
        shape->draw(painter);
    }
}

Group::~Group() {
    for (auto& shape : shapes) {
        delete shape;
    }
}
