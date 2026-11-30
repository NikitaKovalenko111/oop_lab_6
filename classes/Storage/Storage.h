
#ifndef OOP_LAB_4_STORAGE_H
#define OOP_LAB_4_STORAGE_H
#include <vector>
#include <optional>

#include "core/Point/Point.h"
#include "core/Shape/Shape.h"

class Storage {
public:
    Storage();

    bool isEmpty();
    bool hasOverlap(Point& pos);

    int getSelectedCount();
    int size();
    Shape* getByIdx(int idx);

    void moveSelected(int dx, int dy);
    void changeSelectedColor(QColor color);
    std::optional<QRectF> boundingRect();

    void deltaSize(int delta);

    void save(std::ofstream& file);
    void load(std::ifstream& file, ShapeFactory& factory);

    Shape* makeGroup();
    void ungroup();

    bool isSelectedAt(Point& pos);

    std::vector<Shape*> getSelectedShapes();

    void add(Shape* shape);
    void removeSelected(bool forGroup = false);
    void extractExact(Shape* shape);
    void draw(QPainter &painter);
    void toggleSelection(Point& pos);
    void deselectAll();

    Shape* getAt(int idx);
    int getSize();

    void clear();

    void changeSize(Shape* shape, std::vector<float> sizes);

    Shape* getSelectedShape();

    ~Storage();
private:
    std::vector<Shape *> storage;
};


#endif //OOP_LAB_4_STORAGE_H
