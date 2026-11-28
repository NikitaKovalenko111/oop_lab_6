//
// Created by nikit on 10/24/2026.
//

#ifndef OOP_LAB_4_LINE_H
#define OOP_LAB_4_LINE_H
#include "classes/PrimitiveShape/PrimitiveShape.h"
#include "classes/Shape/Shape.h"


class Line: public PrimitiveShape {
public:
    Line(float s, Point& p);

    void draw(QPainter &painter) override;

    std::string getShapeName() override;

    void changeSize(std::vector<float> sizes) override;

    void move(int dx, int dy) override;

    QRectF boundingRect() override;

    bool isClicked(Point& point) override;

    ~Line();

private:
    void setPoints() override;

    Point p1;
    Point p2;
};


#endif //OOP_LAB_4_LINE_H
