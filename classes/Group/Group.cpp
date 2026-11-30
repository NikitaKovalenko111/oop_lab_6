
#include "Group.h"
#include <fstream>
#include <string>

#include "classes/ShapeFactory/ShapeFactory.h"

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
        shape->save(file, level + 1);
    }
}

void Group::deltaSize(int delta) {
    for (auto& shape : shapes) {
        shape->deltaSize(delta);
    }
}

std::vector<QColor> Group::getColors() {
    std::vector<QColor> result;

    for (auto& shape : shapes) {
        if (shape->getColors().size() > 1) {
            for (auto& color : shape->getColors()) {
                result.push_back(color);
            }
        } else {
            result.push_back(shape->getColors()[0]);
        }
    }

    return result;
}

std::vector<Shape*> Group::getShapes() {
    return shapes;
}

void Group::setColors(std::vector<QColor>& colors, std::size_t& index) {
    for (auto* shape : shapes) {
        shape->setColors(colors, index);
    }
}

void Group::load(std::istream &file, ShapeFactory& factory) {
    int size;

    if (!(file >> size) || size < 0) {
        file.setstate(std::ios::failbit);
        return;
    }

    for (int i = 0; i < size; i++) {
        std::string type;

        file >> type;

        Shape* shape = factory.loadShape(type, file);

        if (!shape)
            return;

        this->addShape(shape);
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
