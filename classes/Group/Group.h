//
// Created by nikit on 11/26/2026.
//

#ifndef OOP_LAB_6_GROUP_H
#define OOP_LAB_6_GROUP_H
#include <vector>

#include "classes/Shape/Shape.h"


class Group: public Shape {
private:
    std::vector<Shape*> shapes;
public:
    Group();

    void addShape(Shape* shape);
    void deselectChildren();

    std::vector<Shape*> extractShapes();

    void save(std::ofstream &file, int level) override;

    void changeColor(QColor color) override;
    void move(int dx, int dy) override;
    void draw(QPainter &painter) override;
    bool isClicked(Point &point) override;
    QRectF boundingRect() override;

    std::string getShapeName() override;

    ~Group();
};


#endif //OOP_LAB_6_GROUP_H
