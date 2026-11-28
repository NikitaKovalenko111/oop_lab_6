//
// Created by nikit on 10/25/2026.
//

#include "Rectangle.h"
#include <QPainter>

#include "classes/Point/Point.h"

Rectangle::Rectangle(float width, float height, Point& p): p1(p.getX() - width / 2, p.getY() - height / 2),
                                                           p2(p.getX() + width / 2, p.getY() + height / 2),
                                                           p3(p.getX() + width / 2, p.getY() - height / 2),
                                                           p4(p.getX() - width / 2, p.getY() + height / 2),
                                                           PrimitiveShape({ SizeObject("Длина", width), SizeObject("Ширина", height) }, p) {}

void Rectangle::setPoints() {
    this->p1.setX(center.getX() - sizes[0].getSize() / 2);
    this->p1.setY(center.getY() - sizes[1].getSize() / 2);

    this->p2.setX(center.getX() + sizes[0].getSize() / 2);
    this->p2.setY(center.getY() + sizes[1].getSize() / 2);

    this->p3.setX(center.getX() + sizes[0].getSize() / 2);
    this->p3.setY(center.getY() - sizes[1].getSize() / 2);

    this->p4.setX(center.getX() - sizes[0].getSize() / 2);
    this->p4.setY(center.getY() + sizes[1].getSize() / 2);
}

void Rectangle::draw(QPainter &painter) {
    painter.setBrush(QBrush(this->color));

    QPointF p1(this->p4.getX(), this->p4.getY());
    QPointF p2(this->p3.getX(), this->p3.getY());

    QRectF rect(p1, p2);

    painter.drawRect(rect.normalized());
}

bool Rectangle::isClicked(Point &point) {
    return point.getX() >= this->p1.getX() && point.getX() <= this->p2.getX() && point.getY() >= this->p1.getY() && point.getY() <= this->p2.getY();
}

void Rectangle::move(int dx, int dy) {
    PrimitiveShape::move(dx, dy);

    this->p1.setX(this->p1.getX() + dx);
    this->p1.setY(this->p1.getY() + dy);

    this->p2.setX(this->p2.getX() + dx);
    this->p2.setY(this->p2.getY() + dy);

    this->p3.setX(this->p3.getX() + dx);
    this->p3.setY(this->p3.getY() + dy);

    this->p4.setX(this->p4.getX() + dx);
    this->p4.setY(this->p4.getY() + dy);
}

QRectF Rectangle::boundingRect() {
    QPointF qp1(this->p2.getX(), this->p2.getY());
    QPointF qp2(this->p1.getX(), this->p1.getY());

    return QRectF(qp1, qp2).normalized();
}

std::string Rectangle::getShapeName() {
    return "Rectangle";
}

void Rectangle::changeSize(std::vector<float> sizes) {
    if (sizes.size() != 2 || sizes[0] <= 0 || sizes[1] <= 0)
        return;

    float cx = (p1.getX() + p2.getX()) / 2.0f;
    float cy = (p1.getY() + p2.getY()) / 2.0f;

    float halfWidth = sizes[0] / 2.0f;
    float halfHeight = sizes[1] / 2.0f;

    p1 = Point(cx - halfWidth, cy - halfHeight);
    p2 = Point(cx + halfWidth, cy + halfHeight);
    p3 = Point(cx + halfWidth, cy - halfHeight);
    p4 = Point(cx - halfWidth, cy + halfHeight);

    PrimitiveShape::changeSize(sizes);
}

Rectangle::~Rectangle() {}