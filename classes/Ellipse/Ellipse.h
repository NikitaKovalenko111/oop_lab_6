//
// Created by nikit on 10/25/2026.
//

#ifndef OOP_LAB_4_ELLIPSE_H
#define OOP_LAB_4_ELLIPSE_H
#include "classes/PrimitiveShape/PrimitiveShape.h"
#include "classes/Shape/Shape.h"


class Ellipse: public PrimitiveShape {
public:
    Ellipse(float radiusFirst, float radiusSecond, Point& center);

    void draw(QPainter &painter) override;

    std::string getShapeName() override;

    void changeSize(std::vector<float> sizes) override;

    мщшв

    QRectF boundingRect() override;

    void move(int dx, int dy) override;

    bool isClicked(Point& point) override;

    ~Ellipse();
};


#endif //OOP_LAB_4_ELLIPSE_H
