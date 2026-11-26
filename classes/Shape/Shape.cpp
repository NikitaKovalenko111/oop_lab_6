//
// Created by nikit on 10/22/2026.
//

#include "Shape.h"

Shape::Shape(std::vector<SizeObject> sizes, Point& center): center(center) {
    for (int i = 0; i < sizes.size(); i++) {
        this->sizes.push_back(sizes[i]);
    }
}

std::vector<SizeObject> Shape::getSizes() {
    return this->sizes;
}

Point Shape::getCenter() {
    return this->center;
}

void Shape::drawSelection(QPainter &painter) {
    if (!this->isSelected)
        return;

    painter.save();

    QPen pen(Qt::black);
    pen.setStyle(Qt::DashLine);
    pen.setWidth(1);

    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);

    painter.drawRect(this->boundingRect().adjusted(-4, -4, 4, 4));

    painter.restore();
}

void Shape::changeColor(QColor color) {
    this->color = color;
}

void Shape::move(int dx, int dy) {
    this->center.setX(this->center.getX() + dx);
    this->center.setY(this->center.getY() + dy);
}

QColor Shape::getColor() {
    return this->color;
}

void Shape::changeSize(std::vector<float> sizes) {
    for (int i = 0; i < sizes.size(); i++) {
        this->sizes[i].setSize(sizes[i]);
    }
}

void Shape::select() {
    this->isSelected = true;
}

void Shape::deselect() {
    this->isSelected = false;
}

bool Shape::getIsSelected() {
    return this->isSelected;
}

Shape::~Shape() = default;

