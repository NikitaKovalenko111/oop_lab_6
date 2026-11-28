//
// Created by nikit on 10/24/2026.
//

#include "Line.h"

#include "components/PainterWidget/PainterWidget.h"

Line::Line(float length, Point& p): p1(p.getX()-(length/2), p.getY()), p2(p.getX()+(length/2), p.getY()), PrimitiveShape({ SizeObject("Длина", length) }, p) {}

void Line::setPoints() {
    p1.setX(this->center.getX()-(sizes[0].getSize()/2));
    p1.setY(this->center.getY());

    p2.setX(this->center.getX()+(sizes[0].getSize()/2));
    p2.setY(this->center.getY());
}

void Line::draw(QPainter &painter) {
    painter.setPen(QPen(this->color));

    painter.drawLine(p1.getX(), p1.getY(), p2.getX(), p2.getY());
}

bool Line::isClicked(Point &point) {
    double ax = this->p1.getX();
    double ay = this->p1.getY();

    double bx = this->p2.getX();
    double by = this->p2.getY();

    double px = point.getX();
    double py = point.getY();

    double dx = bx - ax;
    double dy = by - ay;

    double lengthSquared = dx * dx + dy * dy;

    double t = 0;

    if (lengthSquared > 0) {
        t = ((px - ax) * dx + (py - ay) * dy) / lengthSquared;
        t = std::clamp(t, 0.0, 1.0);
    }

    double closestX = ax + t * dx;
    double closestY = ay + t * dy;

    double distance = std::hypot(px - closestX, py - closestY);

    return distance <= 5.0;
}

void Line::move(int dx, int dy) {
    PrimitiveShape::move(dx, dy);

    this->p1.setX(this->p1.getX() + dx);
    this->p1.setY(this->p1.getY() + dy);

    this->p2.setX(this->p2.getX() + dx);
    this->p2.setY(this->p2.getY() + dy);
}

QRectF Line::boundingRect() {
    QPointF qp1(this->p1.getX(), this->p1.getY());
    QPointF qp2(this->p2.getX(), this->p2.getY());

    return QRectF(qp1, qp2).normalized().adjusted(-1, -1, 1, 1);
}

std::string Line::getShapeName() {
    return "Line";
}

void Line::changeSize(std::vector<float> sizes) {
    if (sizes.size() != 1 || sizes[0] <= 0)
        return;

    float cx = (p1.getX() + p2.getX()) / 2.0f;
    float cy = (p1.getY() + p2.getY()) / 2.0f;

    float half = sizes[0] / 2.0f;

    p1 = Point(cx - half, cy);
    p2 = Point(cx + half, cy);

    PrimitiveShape::changeSize(sizes);
}

Line::~Line() {}