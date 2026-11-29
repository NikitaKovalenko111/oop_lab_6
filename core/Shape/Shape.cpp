//
// Created by nikit on 10/22/2026.
//

#include "Shape.h"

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

