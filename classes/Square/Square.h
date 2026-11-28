//
// Created by nikit on 10/22/2026.
//

#ifndef OOP_LAB_4_SQUARE_H
#define OOP_LAB_4_SQUARE_H
#include "classes/PrimitiveShape/PrimitiveShape.h"
#include "classes/Shape/Shape.h"


class Square: public PrimitiveShape {
public:
    Square(float s, Point& p);

    void draw(QPainter &painter) override;

    std::string getShapeName() override;

    void changeSize(std::vector<float> sizes) override;

    void move(int dx, int dy) override;

    QRectF boundingRect() override;

    bool isClicked(Point& point) override;

    ~Square();

private:
    void setPoints() override;

    Point p1;
    Point p2;
    Point p3;
    Point p4;
};


#endif //OOP_LAB_4_SQUARE_H
