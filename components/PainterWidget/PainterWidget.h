//
// Created by nikit on 10/6/2026.
//

#ifndef OOP_LAB_4_PAINTERWIDGET_H
#define OOP_LAB_4_PAINTERWIDGET_H

#include <QWidget>
#include <QPaintEvent>

#include "classes/CommandManager/CommandManager.h"
#include "classes/EditorShapeFactory/EditorShapeFactory.h"
#include "core/Point/Point.h"
#include "core/PrimitiveShape/PrimitiveShape.h"
#include "classes/Storage/Storage.h"


class PainterWidget : public QWidget {
    Q_OBJECT

public:
    void setStorage(Storage *storage);
    void setManager(CommandManager *commandManager);
    void setFactory(EditorShapeFactory *shapeFactory);

    Shape* getSelectedShape();
    Shape* getSelectedShapeToCreate();

    int getSelectedShapesCount();

    void save(std::ofstream& file);
    void load(std::ifstream& file);

    explicit PainterWidget(QWidget *parent = nullptr);

public slots:
    void changeShape(std::string shape);
    void changeShapeSize(int size, std::string sizeObjectName);
    void changeColor(QColor color);
    void updateMinSize();
    void makeGroup();
    void ungroup();

signals:
    void manySelected();
    void oneSelected();
    void noOneSelected();
    void shapeSizeReseted();

private:
    Point *clickedPoint = nullptr;
    Storage* storage = nullptr;
    Qt::Key pressedKey = Qt::Key();
    PrimitiveShape* selectedShapeToCreate = nullptr;
    QPointF previousPressedPoint;
    CommandManager* commandManager = nullptr;
    EditorShapeFactory* shapeFactory = nullptr;

    bool isDragging = false;

    bool isFit(QRectF rect);

    ~PainterWidget();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
};


#endif //OOP_LAB_4_PAINTERWIDGET_H
