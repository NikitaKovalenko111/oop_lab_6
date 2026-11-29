#ifndef OOP_LAB_6_PRIMITIVESHAPE_H
#define OOP_LAB_6_PRIMITIVESHAPE_H
#include <qcolor.h>

#include "classes/Point/Point.h"
#include <vector>

#include "classes/Shape/Shape.h"
#include "classes/SizeObject/SizeObject.h"


class PrimitiveShape: public Shape {
public:
    virtual ~PrimitiveShape();

    void move(int dx, int dy) override;

    Point getCenter();

    PrimitiveShape(std::vector<SizeObject> sizes, Point& center);

    void save(std::ofstream& file, int level) override;
    void load(std::istream &stream, ShapeFactory& factory) override;

    std::vector<QColor> getColors() override;
    void setColors(std::vector<QColor>& colors, std::size_t& index) override;

    void changeColor(QColor color) override;

    virtual void changeSize(std::vector<float> sizes);

    virtual std::vector<SizeObject> getSizes();
protected:
    virtual void setPoints() {}

    QColor color = QColor("red");
    std::vector<SizeObject> sizes;
    Point center;
};


#endif //OOP_LAB_6_PRIMITIVESHAPE_H
