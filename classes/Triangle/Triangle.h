//
// Created by nikit on 10/24/2026.
//

#ifndef OOP_LAB_4_TRIANGLE_H
#define OOP_LAB_4_TRIANGLE_H
#include "classes/Point/Point.h"

#include "classes/PrimitiveShape/PrimitiveShape.h"
#include "classes/Shape/Shape.h"


class Triangle: public PrimitiveShape {
public:
    Triangle(float s, Point& p);

    void draw(QPainter &painter) override;

    std::string getShapeName() override;

    void changeSize(std::vector<float> sizes) override;

    void move(int dx, int dy) override;

    QRectF boundingRect() override;

    bool isClicked(Point& point) override;

    ~Triangle();

private:
    void setPoints() override;

    Point p1;
    Point p2;
    Point p3;
};


#endif //OOP_LAB_4_TRIANGLE_H
