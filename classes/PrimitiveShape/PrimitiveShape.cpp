
#include "PrimitiveShape.h"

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

void PrimitiveShape::move(int dx, int dy) {
    this->center.setX(this->center.getX() + dx);
    this->center.setY(this->center.getY() + dy);
}

void PrimitiveShape::changeColor(QColor color) {
    this->color = color;
}

QColor PrimitiveShape::getColor() {
    return this->color;
}

void PrimitiveShape::changeSize(std::vector<float> sizes) {
    for (int i = 0; i < sizes.size(); i++) {
        this->sizes[i].setSize(sizes[i]);
    }
}

PrimitiveShape::~PrimitiveShape() {}


