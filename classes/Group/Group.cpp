
#include "Group.h"
#include <fstream>
#include <string>

#include "classes/PrimitiveShape/PrimitiveShape.h"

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

void Group::save(std::ofstream &file, int level) {
    for (int i = 0; i < level; i++) {
        file << "\t";
    }

    file << "Group" << " " << this->shapes.size() << "\n";

    for (auto& shape : shapes) {
        if (shape->getShapeName() == "Group") {
            Group* group = dynamic_cast<Group*>(shape);

            group->save(file, level + 1);
        } else {
            PrimitiveShape* prShape = dynamic_cast<PrimitiveShape*>(shape);

            prShape->save(file, level + 1);
        }
    }
}

std::string Group::getShapeName() {
    return "Group";
}

void Group::draw(QPainter &painter) {
    for (auto& shape : shapes) {
        painter.save();
        shape->draw(painter);
        painter.restore();
    }
}

std::vector<Shape*> Group::extractShapes() {
    std::vector<Shape*> result = shapes;
    shapes.clear();

    return result;
}

bool Group::isClicked(Point &point) {
    for (auto& shape : shapes) {
        if (shape->isClicked(point)) {
            return true;
        }
    }

    return false;
}

void Group::deselectChildren() {
    for (auto& shape : shapes) {
        shape->deselect();
    }
}

QRectF Group::boundingRect() {
    QRectF rect;

    for (auto& shape : shapes) {
        rect = rect.united(shape->boundingRect());
    }

    return rect;
}

void Group::addShape(Shape *shape) {
    this->shapes.push_back(shape);
}

Group::~Group() {
    for (auto& shape : shapes) {
        delete shape;
    }
}
