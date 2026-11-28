//
// Created by nikit on 10/22/2026.
//

#include "Square.h"

#include "components/PainterWidget/PainterWidget.h"

Square::Square(float size, Point& p): p1(p.getX() - size / 2, p.getY() - size / 2),
  p2(p.getX() + size / 2, p.getY() + size / 2),
  p3(p.getX() + size / 2, p.getY() - size / 2),
  p4(p.getX() - size / 2, p.getY() + size / 2),
  PrimitiveShape({ SizeObject("Длина", size) }, p) {}

void Square::setPoints() {
    this->p1.setX(center.getX() - sizes[0].getSize() / 2);
    this->p1.setY(center.getY() - sizes[0].getSize() / 2);

    this->p2.setX(center.getX() + sizes[0].getSize() / 2);
    this->p2.setY(center.getY() + sizes[0].getSize() / 2);

    this->p3.setX(center.getX() + sizes[0].getSize() / 2);
    this->p3.setY(center.getY() - sizes[0].getSize() / 2);

    this->p4.setX(center.getX() - sizes[0].getSize() / 2);
    this->p4.setY(center.getY() + sizes[0].getSize() / 2);
}

void Square::draw(QPainter &painter) {
    painter.setBrush(QBrush(this->color));

    QPointF p1(this->p4.getX(), this->p4.getY());
    QPointF p2(this->p3.getX(), this->p3.getY());

    QRectF rect(p1, p2);

    painter.drawRect(rect.normalized());
}

bool Square::isClicked(Point &point) {
    return point.getX() >= this->p1.getX() && point.getX() <= this->p2.getX() && point.getY() >= this->p1.getY() && point.getY() <= this->p2.getY();
}

void Square::move(int dx, int dy) {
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

QRectF Square::boundingRect() {
    QPointF p1(this->p2.getX(), this->p2.getY());
    QPointF p2(this->p1.getX(), this->p1.getY());

    return QRectF(p1, p2).normalized();
}

std::string Square::getShapeName() {
    return "Square";
}

void Square::changeSize(std::vector<float> sizes) {
    if (sizes.size() != 1 || sizes[0] <= 0)
        return;

    float cx = (p1.getX() + p2.getX()) / 2.0f;
    float cy = (p1.getY() + p2.getY()) / 2.0f;

    float half = sizes[0] / 2.0f;

    p1 = Point(cx - half, cy - half);
    p2 = Point(cx + half, cy + half);
    p3 = Point(cx + half, cy - half);
    p4 = Point(cx - half, cy + half);

    PrimitiveShape::changeSize(sizes);
}

Square::~Square() {}