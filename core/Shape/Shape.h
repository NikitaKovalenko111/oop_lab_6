
#ifndef OOP_LAB_4_SHAPE_H
#define OOP_LAB_4_SHAPE_H

#include "core/Point/Point.h"
#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>
#include <QPainter>

#include "core/SizeObject/SizeObject.h"

#include "core/Export.h"



class ShapeFactory;

class CORE_EXPORT Shape {
public:
    virtual ~Shape() = 0;
    virtual void draw(QPainter &painter) = 0;
    virtual bool isClicked(Point &point) = 0;
    virtual void move(int dx, int dy) = 0;

    virtual QRectF boundingRect() = 0;

    virtual void changeColor(QColor color) = 0;
    virtual std::vector<QColor> getColors() = 0;
    virtual void setColors(std::vector<QColor>& colors, std::size_t& index) = 0;

    virtual void deltaSize(int delta) = 0;

    virtual void save(std::ofstream& file, int level) = 0;
    virtual void load(std::istream& stream, ShapeFactory& factory) = 0;

    Shape() = default;

    void select();
    void deselect();
    void drawSelection(QPainter &painter);

    virtual std::string getShapeName() = 0;

    bool getIsSelected();
protected:
    bool isSelected = false;
};


#endif //OOP_LAB_4_SHAPE_H
