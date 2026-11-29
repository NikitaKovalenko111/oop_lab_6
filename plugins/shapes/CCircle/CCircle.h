//
// Created by nikit on 10/4/2026.
//

#ifndef OOP_LAB_4_CCIRCLE_H
#define OOP_LAB_4_CCIRCLE_H

#include <QPainter>

#include "core/Point/Point.h"
#include "core/PrimitiveShape/PrimitiveShape.h"
#include "core/Shape/Shape.h"

class CCircle: public PrimitiveShape {
    public:
    CCircle(float radius, Point& center);

    void draw(QPainter &painter) override;

    bool isClicked(Point& point) override;

    void changeSize(std::vector<float> sizes) override;

    QRectF boundingRect() override;

    void move(int dx, int dy) override;

    std::string getShapeName() override;

    ~CCircle();
};


#endif //OOP_LAB_4_CCIRCLE_H
