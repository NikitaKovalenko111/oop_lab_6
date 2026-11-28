
#include "CCircle.h"

CCircle::CCircle(float radius, Point& center) : PrimitiveShape({ SizeObject("Радиус", radius) }, center) {}

void CCircle::draw(QPainter &painter) {
    painter.setBrush(QBrush(this->color));

    QPointF centerPoint(center.getX(), center.getY());

    painter.drawEllipse(centerPoint, this->sizes[0].getSize(), this->sizes[0].getSize());
}

void CCircle::move(int dx, int dy) {
    PrimitiveShape::move(dx, dy);
}

void CCircle::load(std::istringstream &stream) {
    float radius, x, y;
    std::string colorName;

    stream >> radius;
    stream >> x >> y;
    stream >> colorName;

    Point center(x, y);

    QColor color = QColor::fromString(colorName);

    this->center.setX(center.getX());
    this->center.setY(center.getY());
    this->color = color;

    this->sizes.push_back({ "Радиус", radius });

    this->setPoints();
}

QRectF CCircle::boundingRect() {
    float radius = this->sizes[0].getSize();

    return QRectF(
        center.getX() - radius,
        center.getY() - radius,
        radius * 2,
        radius * 2
    );
}

bool CCircle::isClicked(Point &point) {
    double dist = sqrt((this->center.getX() - point.getX())*(this->center.getX() - point.getX()) + (this->center.getY() - point.getY())*(this->center.getY() - point.getY()));

    return dist < this->sizes[0].getSize();
}

std::string CCircle::getShapeName() {
    return "Circle";
}

void CCircle::changeSize(std::vector<float> sizes) {
    this->sizes[0].setSize(sizes[0]);
}

CCircle::~CCircle() {}
