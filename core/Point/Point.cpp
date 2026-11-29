//
// Created by nikit on 10/4/2026.
//

#include "Point.h"

Point::Point(float x, float y) {
    this->x = x;
    this->y = y;
}

Point &Point::operator=(const Point &p) {
    this->x = p.x;
    this->y = p.y;

    return *this;
}

float Point::getX() const {
    return this->x;
}

float Point::getY() const {
    return this->y;
}

void Point::setX(float x) {
    this->x = x;
}

void Point::setY(float y) {
    this->y = y;
}
