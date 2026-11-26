//
// Created by nikit on 10/25/2026.
//

#include "Ellipse.h"

Ellipse::Ellipse(float radiusFirst, float radiusSecond, Point& center) : PrimitiveShape({ SizeObject("Горизонтальный радиус", radiusFirst), SizeObject("Вертикальный радиус", radiusSecond) }, center) {}

void Ellipse::draw(QPainter &painter) {
    painter.setBrush(QBrush(this->color));

    QPointF centerPoint(center.getX(), center.getY());

    painter.drawEllipse(centerPoint, this->sizes[0].getSize(), this->sizes[1].getSize());
}

void Ellipse::move(int dx, int dy) {
    PrimitiveShape::move(dx, dy);
}

bool Ellipse::isClicked(Point &point) {
    double dist = ((point.getX() - this->center.getX()) * (point.getX() - this->center.getX())/(this->sizes[0].getSize()*this->sizes[0].getSize())) + ((point.getY()-this->center.getY()) * (point.getY() - this->center.getY())/(this->sizes[1].getSize()*this->sizes[1].getSize()));

    return dist <= 1;
}

QRectF Ellipse::boundingRect() {
    int horizontalRadius = this->sizes[0].getSize();
    int verticalRadius = this->sizes[1].getSize();

    return QRectF(
    center.getX() - horizontalRadius,
    center.getY() - verticalRadius,
    horizontalRadius * 2,
    verticalRadius * 2);
}

std::string Ellipse::getShapeName() {
    return "Ellipse";
}

void Ellipse::changeSize(std::vector<float> sizes) {
    this->sizes[0].setSize(sizes[0]);
    this->sizes[1].setSize(sizes[1]);
}

Ellipse::~Ellipse() {}
