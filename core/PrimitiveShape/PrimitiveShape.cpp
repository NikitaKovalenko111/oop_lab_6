
#include "PrimitiveShape.h"
#include <fstream>
#include <string>


PrimitiveShape::PrimitiveShape(std::vector<SizeObject> sizes, Point& center): Shape(), center(center) {
    for (int i = 0; i < sizes.size(); i++) {
        this->sizes.push_back(sizes[i]);
    }
}

std::vector<SizeObject> PrimitiveShape::getSizes() {
    return this->sizes;
}

Point PrimitiveShape::getCenter() {
    return this->center;
}

void PrimitiveShape::deltaSize(int delta) {
    std::vector<float> newSizes;

    for (auto& size : this->sizes) {
        newSizes.push_back(size.getSize() + delta);
    }

    this->changeSize(newSizes);
}

void PrimitiveShape::load(std::istream &stream, ShapeFactory& factory) {
    std::vector<float> loadedSizes(sizes.size());
    float x, y;
    std::string colorName;

    for (auto& size: loadedSizes) {
        if (!(stream >> size)) {
            return;
        }
    }

    if (!(stream >> colorName >> x >> y))
        return;

    Point center(x, y);

    QColor color = QColor::fromString(colorName);

    this->center.setX(center.getX());
    this->center.setY(center.getY());

    this->changeColor(color);
    this->changeSize(loadedSizes);
}

void PrimitiveShape::move(int dx, int dy) {
    this->center.setX(this->center.getX() + dx);
    this->center.setY(this->center.getY() + dy);
}

void PrimitiveShape::save(std::ofstream &file, int level) {
    for (int i = 0; i < level; i++) {
        file << "\t";
    }

    file << this->getShapeName() << " ";

    for (auto& size : this->sizes) {
        file << std::to_string(size.getSize()) << " ";
    }

    file << this->getColors()[0].name().toStdString() << " ";
    file << this->getCenter().getX() << " " << this->getCenter().getY();

    file << "\n";
}

void PrimitiveShape::changeColor(QColor color) {
    this->color = color;
}

void PrimitiveShape::setColors(std::vector<QColor>& colors, std::size_t& index) {
    changeColor(colors.at(index));
    index++;
}

std::vector<QColor> PrimitiveShape::getColors() {
    return {this->color};
}

void PrimitiveShape::changeSize(std::vector<float> sizes) {
    for (int i = 0; i < sizes.size(); i++) {
        this->sizes[i].setSize(sizes[i]);
    }

    this->setPoints();
}

PrimitiveShape::~PrimitiveShape() {}


