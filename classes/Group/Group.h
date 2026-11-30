
#ifndef OOP_LAB_6_GROUP_H
#define OOP_LAB_6_GROUP_H
#include <vector>

#include "core/Shape/Shape.h"


class Group: public Shape {
private:
    std::vector<Shape*> shapes;
public:
    Group();

    void addShape(Shape* shape);
    void deselectChildren();

    std::vector<Shape*> extractShapes();

    void save(std::ofstream &file, int level) override;
    void load(std::istream &file, ShapeFactory& factory) override;

    void deltaSize(int delta) override;

    void changeColor(QColor color) override;
    std::vector<QColor> getColors() override;
    void setColors(std::vector<QColor> &colors, std::size_t &index) override;

    void move(int dx, int dy) override;
    void draw(QPainter &painter) override;
    bool isClicked(Point &point) override;
    QRectF boundingRect() override;

    std::vector<Shape*> getShapes();
    std::string getShapeName() override;

    ~Group();
};


#endif //OOP_LAB_6_GROUP_H
