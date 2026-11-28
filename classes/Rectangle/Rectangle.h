//
// Created by nikit on 10/25/2026.
//

#ifndef OOP_LAB_4_RECTANGLE_H
#define OOP_LAB_4_RECTANGLE_H
#include "classes/PrimitiveShape/PrimitiveShape.h"
#include "classes/Shape/Shape.h"


class Rectangle: public PrimitiveShape {
public:
    Rectangle(float width, float height, Point& p);

    void draw(QPainter &painter) override;

    std::string getShapeName() override;

    void changeSize(std::vector<float> sizes) override;

    void move(int dx, int dy) override;

    QRectF boundingRect() override;

    bool isClicked(Point& point) override;

    ~Rectangle();

private:
    void setPoints() override;

    Point p1;
    Point p2;
    Point p3;
    Point p4;
};


#endif //OOP_LAB_4_RECTANGLE_H
