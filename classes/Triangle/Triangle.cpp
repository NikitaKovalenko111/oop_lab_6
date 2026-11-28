
#include "Triangle.h"

#include "components/PainterWidget/PainterWidget.h"

Triangle::Triangle(float size, Point& p): p1(p.getX(), p.getY()-((sqrt(3)*size)/3)),
p2(p.getX()-(size/2), p.getY()+((sqrt(3)*size)/6)),
p3(p.getX()+(size/2), p.getY()+((sqrt(3)*size)/6)),
PrimitiveShape({ SizeObject("Длина", size) }, p) {}

void Triangle::setPoints() {
    this->p1.setX(center.getX());
    this->p1.setY(center.getY()-((sqrt(3)*sizes[0].getSize())/3));

    this->p2.setX(center.getX()-(sizes[0].getSize()/2));
    this->p2.setY(center.getY()+((sqrt(3)*sizes[0].getSize())/6));

    this->p3.setX(center.getX()+(sizes[0].getSize()/2));
    this->p3.setY(center.getY()+((sqrt(3)*sizes[0].getSize())/6));
}

void Triangle::draw(QPainter &painter) {
    painter.setBrush(QBrush(this->color));

    QPointF points[3] = {
        QPointF(p1.getX(), p1.getY()),
        QPointF(p2.getX(), p2.getY()),
        QPointF(p3.getX(), p3.getY())
    };

    painter.drawPolygon(points, 3);
}

bool Triangle::isClicked(Point &point) {
    QPointF qp1(this->p1.getX(), this->p1.getY());
    QPointF qp2(this->p2.getX(), this->p2.getY());
    QPointF qp3(this->p3.getX(), this->p3.getY());

    QPointF clickedPoint(point.getX(), point.getY());

    QPolygonF triangle;

    triangle << qp1 << qp2 << qp3;

    return triangle.containsPoint(clickedPoint, Qt::OddEvenFill);
}

std::string Triangle::getShapeName() {
    return "Triangle";
}

void Triangle::move(int dx, int dy) {
    PrimitiveShape::move(dx, dy);

    this->p1.setX(this->p1.getX() + dx);
    this->p1.setY(this->p1.getY() + dy);

    this->p2.setX(this->p2.getX() + dx);
    this->p2.setY(this->p2.getY() + dy);

    this->p3.setX(this->p3.getX() + dx);
    this->p3.setY(this->p3.getY() + dy);
}

void Triangle::changeSize(std::vector<float> sizes) {
    if (sizes.size() != 1 || sizes[0] <= 0)
        return;

    float oldSize = this->sizes[0].getSize();

    float cx = (p2.getX() + p3.getX()) / 2.0f;
    float cy = p1.getY() + std::sqrt(3.0f) * oldSize / 3.0f;

    float size = sizes[0];

    p1 = Point(cx, cy - std::sqrt(3.0f) * size / 3.0f);
    p2 = Point(cx - size / 2.0f, cy + std::sqrt(3.0f) * size / 6.0f);
    p3 = Point(cx + size / 2.0f, cy + std::sqrt(3.0f) * size / 6.0f);

    PrimitiveShape::changeSize(sizes);
}

QRectF Triangle::boundingRect() {
    QPointF qp1(this->p1.getX(), this->p1.getY());
    QPointF qp2(this->p2.getX(), this->p2.getY());
    QPointF qp3(this->p3.getX(), this->p3.getY());

    QPolygonF triangle;
    triangle << qp1 << qp2 << qp3;

    return triangle.boundingRect();
}

Triangle::~Triangle() {}