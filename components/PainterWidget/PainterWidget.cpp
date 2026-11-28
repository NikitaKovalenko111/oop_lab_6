
#include "PainterWidget.h"
#include <QPainter>

#include "classes/CCircle/CCircle.h"
#include "classes/EditorShapeFactory/EditorShapeFactory.h"
#include "classes/Storage/Storage.h"

#include <fstream>

PainterWidget::PainterWidget(QWidget *parent) : QWidget(parent) {
    this->setFocusPolicy(Qt::StrongFocus);

    Point *point = new Point(0, 0);

    EditorShapeFactory factory;

    std::string type = "Circle";
    Shape* shape = factory.createShape(type, {40}, *point);
    PrimitiveShape* prShape = dynamic_cast<PrimitiveShape*>(shape);

    this->selectedShapeToCreate = prShape;

    delete point;
}

void PainterWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    painter.fillRect(this->rect(), Qt::white);

    this->storage->draw(painter);
}

void PainterWidget::updateMinSize() {
    int minWidth = 1;
    int minHeight = 1;

    for (int i = 0; i < storage->size(); i++) {
        QRectF rect = storage->getByIdx(i)->boundingRect();

        minWidth = std::max(minWidth, static_cast<int>(std::ceil(rect.right())) + 1);
        minHeight = std::max(minHeight, static_cast<int>(std::ceil(rect.bottom())) + 1);
    }

    setMinimumSize(minWidth, minHeight);
}

void PainterWidget::setStorage(Storage *storage) {
    this->storage = storage;
}

void PainterWidget::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Delete) {
        this->storage->removeSelected();
        this->isDragging = false;

        updateMinSize();

        emit noOneSelected();
        update();
    }

    int dx = 0;
    int dy = 0;

    switch (event->key()) {
        case Qt::Key_Up:
            dy = -10;
            break;

        case Qt::Key_Down:
            dy = 10;
            break;

        case Qt::Key_Left:
            dx = -10;
            break;

        case Qt::Key_Right:
            dx = 10;
            break;

        default:
            return;
    }

    auto box = this->storage->boundingRect();

    if (!box)
        return;

    QRectF movedBox = box->translated(dx, dy);

    if (this->isFit(movedBox)) {
        this->storage->moveSelected(dx, dy);
        updateMinSize();
        update();
    }
}

void PainterWidget::mouseMoveEvent(QMouseEvent *event) {
    if (this->isDragging && this->storage->getSelectedCount() > 0) {
        int dx = event->pos().x() - this->previousPressedPoint.x();
        int dy = event->pos().y() - this->previousPressedPoint.y();

        std::optional<QRectF> boundingBox = this->storage->boundingRect();

        QRectF boundingBoxMovedDx = QRectF(QPointF(boundingBox->topLeft().x()+dx, boundingBox->topLeft().y()), QPointF(boundingBox->bottomRight().x()+dx, boundingBox->bottomRight().y()));
        QRectF boundingBoxMovedDy = QRectF(QPointF(boundingBox->topLeft().x(), boundingBox->topLeft().y()+dy), QPointF(boundingBox->bottomRight().x(), boundingBox->bottomRight().y()+dy));

        if (!this->isFit(boundingBoxMovedDx)) {
            dx = 0;
        }

        if (!this->isFit(boundingBoxMovedDy)) {
            dy = 0;
        }

        this->storage->moveSelected(dx, dy);
        this->previousPressedPoint = event->pos();

        updateMinSize();

        update();
    }
}

void PainterWidget::mouseReleaseEvent(QMouseEvent *event) {
    this->isDragging = false;
}

void PainterWidget::mousePressEvent(QMouseEvent *event) {
    this->previousPressedPoint = event->pos();

    if (event->button() == Qt::LeftButton) {
        delete this->clickedPoint;

        Point *point = new Point(event->pos().x(), event->pos().y());

        this->clickedPoint = point;

        bool clickedAny = storage->hasOverlap(*point);

        if (event->modifiers() == Qt::ControlModifier) {
            storage->toggleSelection(*point);
            isDragging = false;
        } else if (storage->isSelectedAt(*point)) {
            isDragging = true;
        } else if (clickedAny || storage->getSelectedCount() > 0) {
            storage->deselectAll();

            if (clickedAny) {
                storage->toggleSelection(*point);
                isDragging = true;
            } else {
                isDragging = false;
            }
        } else {
            Shape *sq;

            std::vector<float> sizes(this->selectedShapeToCreate->getSizes().size());

            for (int i = 0; i < this->selectedShapeToCreate->getSizes().size(); ++i) {
                sizes[i] = this->selectedShapeToCreate->getSizes()[i].getSize();
            }

            EditorShapeFactory factory;

            std::string type = this->getSelectedShapeToCreate()->getShapeName();
            sq = factory.createShape(type, sizes, *point);

            if (!sq)
                return;

            QRectF sqBox = sq->boundingRect();

            if (!this->isFit(sqBox)) {
                delete sq;
                return;
            }

            sq->changeColor(this->selectedShapeToCreate->getColor());

            this->storage->add(sq);
            updateMinSize();
        }

        if (this->storage->getSelectedCount() > 1) {
            emit manySelected();
        } else if (this->storage->getSelectedCount() == 1) {
            emit oneSelected();
        } else {
            emit noOneSelected();
        }

        update();
        this->setFocus(Qt::MouseFocusReason);
    }
}

void PainterWidget::changeColor(QColor color) {
    if (this->storage->getSelectedCount() > 0) {
        this->storage->changeSelectedColor(color);

        update();
    } else {
        this->selectedShapeToCreate->changeColor(color);
    }
}

void PainterWidget::changeShape(std::string shapeName) {
    this->storage->deselectAll();
    delete this->selectedShapeToCreate;

    Point* point = new Point(0, 0);

    std::vector<float> sizes({ 40, 80 });
    EditorShapeFactory factory;

    Shape* shape = factory.createShape(shapeName, sizes, *point);
    PrimitiveShape* prShape = dynamic_cast<PrimitiveShape*>(shape);

    if (prShape) {
        this->selectedShapeToCreate = prShape;
    }

    delete point;
    emit noOneSelected();
    update();
}

bool PainterWidget::isFit(QRectF rect) {
    QRectF widgetBox = this->rect();

    return widgetBox.contains(rect);
}

Shape *PainterWidget::getSelectedShape() {
    return this->storage->getSelectedShape();
}

Shape* PainterWidget::getSelectedShapeToCreate() {
    return this->selectedShapeToCreate;
}

int PainterWidget::getSelectedShapesCount() {
    return this->storage->getSelectedCount();
}

void PainterWidget::makeGroup() {
    if (storage->getSelectedCount() < 2)
        return;

    storage->makeGroup();

    emit oneSelected();
    update();
    setFocus();
}

void PainterWidget::ungroup() {
    storage->ungroup();

    emit manySelected();
    update();
    setFocus();
}

void PainterWidget::changeShapeSize(int size, std::string shapeObjectName) {
    if (this->storage->getSelectedShape() == nullptr) {
        std::vector<SizeObject> sizes = this->selectedShapeToCreate->getSizes();
        std::vector<float> sizesNums(sizes.size());

        for (int i = 0; i < sizes.size(); i++) {
            if (sizes[i].getName() == shapeObjectName) {
                sizes[i].setSize(size);
                break;
            }
        }

        for (int i = 0; i < sizes.size(); i++) {
            sizesNums[i] = sizes[i].getSize();
        }

        this->selectedShapeToCreate->changeSize(sizesNums);
    } else {
        PrimitiveShape* prShape = dynamic_cast<PrimitiveShape *>(this->storage->getSelectedShape());

        if (!prShape) {
            return;
        }

        std::vector<SizeObject> sizes = prShape->getSizes();
        std::vector<float> sizesNums(sizes.size());

        for (int i = 0; i < sizes.size(); i++) {
            sizesNums[i] = sizes[i].getSize();
        }

        for (int i = 0; i < sizes.size(); i++) {
            if (sizes[i].getName() == shapeObjectName) {
                sizesNums[i] = size;
                break;
            }
        }

        prShape->changeSize(sizesNums);

        if (!this->isFit(this->storage->getSelectedShape()->boundingRect())) {
            for (int i = 0; i < sizes.size(); i++) {
                sizesNums[i] = sizes[i].getSize();
            }

            prShape->changeSize(sizesNums);
            emit this->shapeSizeReseted();
            return;
        }

        updateMinSize();
        update();
    }
}

void PainterWidget::save(std::ofstream &file) {
    file << "\n";

    this->selectedShapeToCreate->save(file, 0);
}

PainterWidget::~PainterWidget() {
    std::ofstream file;

    file.open("./../save.txt", std::ofstream::out | std::ofstream::app);

    if (file.is_open()) {
        this->save(file);
    }

    file.close();

    delete this->selectedShapeToCreate;
    delete this->clickedPoint;
}
