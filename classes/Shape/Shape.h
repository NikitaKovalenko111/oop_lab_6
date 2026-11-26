//
// Created by nikit on 10/22/2026.
//

#ifndef OOP_LAB_4_SHAPE_H
#define OOP_LAB_4_SHAPE_H

#include "classes/Point/Point.h"
#include <QPainter>

#include "classes/SizeObject/SizeObject.h"

class Shape {
public:
    virtual ~Shape() = 0;
    virtual void draw(QPainter &painter) = 0;
    virtual bool isClicked(Point &point) = 0;
    virtual void move(int dx, int dy);

    virtual QRectF boundingRect() = 0;

    Point getCenter();

    Shape(std::vector<SizeObject> sizes, Point& center);

    void changeColor(QColor color);
    QColor getColor();

    void select();
    void deselect();
    void drawSelection(QPainter &painter);

    virtual void changeSize(std::vector<float> sizes);

    virtual std::vector<SizeObject> getSizes();

    virtual std::string getShapeName() = 0;

    bool getIsSelected();
protected:
    bool isSelected = false;
    QColor color = QColor("red");
    std::vector<SizeObject> sizes;
    Point center;
};


#endif //OOP_LAB_4_SHAPE_H
