
#include "PainterWidget.h"
#include <algorithm>
#include <cmath>
#include <QKeyEvent>
#include <QMouseEvent>

#include "classes/EditorShapeFactory/EditorShapeFactory.h"
#include "classes/Storage/Storage.h"

#include <fstream>

#include "plugins/commands/AddCommand/AddCommand.h"
#include "plugins/commands/ChangeColorCommand/ChangeColorCommand.h"
#include "plugins/commands/ChangeSizeCommand/ChangeSizeCommand.h"
#include "plugins/commands/DeleteCommand/DeleteCommand.h"
#include "plugins/commands/GroupCommand/GroupCommand.h"
#include "plugins/commands/MoveCommand/MoveCommand.h"
#include "plugins/commands/UngroupCommand/UngroupCommand.h"
#include "core/Point/Point.h"
#include "core/Shape/Shape.h"
#include "core/PrimitiveShape/PrimitiveShape.h"
#include "plugins/commands/DeltaSizeCommand/DeltaSizeCommand.h"

PainterWidget::PainterWidget(QWidget *parent) : QWidget(parent) {
    this->setFocusPolicy(Qt::StrongFocus);
}

void PainterWidget::load(std::ifstream &file) {
    this->commandManager->clearHistory();

    this->storage->load(file, *this->shapeFactory);

    isDragging = false;

    updateMinSize();
    emit noOneSelected();
    update();
}

void PainterWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    painter.fillRect(this->rect(), Qt::white);

    this->storage->draw(painter);
}

void PainterWidget::updateMinSize() {
    int minWidth = 400;
    int minHeight = 300;

    for (int i = 0; i < storage->size(); i++) {
        QRectF rect = storage->getByIdx(i)->boundingRect();

        minWidth = std::max(minWidth, static_cast<int>(std::ceil(rect.right())));
        minHeight = std::max(minHeight, static_cast<int>(std::ceil(rect.bottom())));
    }

    setMinimumSize(minWidth, minHeight);
}

void PainterWidget::setStorage(Storage *storage) {
    this->storage = storage;
}

void PainterWidget::setManager(CommandManager *commandManager) {
    this->commandManager = commandManager;
}

void PainterWidget::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Z && event->modifiers() == Qt::ControlModifier) {
        this->commandManager->undoCommand();
        updateMinSize();

        return;
    }

    if (event->key() == Qt::Key_Plus) {
        this->commandManager->executeCommand(new DeltaSizeCommand(10), this->storage->getSelectedShapes());

        auto box = this->storage->boundingRect();

        if (!box) {
            return;
        }

        QRectF rect = box.value_or(QRectF());

        if (!this->isFit(rect)) {
            this->commandManager->undoCommand();
        }

        if (this->storage->getSelectedCount() == 1) {
            emit oneSelected();
        } else if (this->storage->getSelectedCount() > 1) {
            emit manySelected();
        }

        updateMinSize();
        update();
    }

    if (event->key() == Qt::Key_Minus) {
        this->commandManager->executeCommand(new DeltaSizeCommand(-10), this->storage->getSelectedShapes());

        if (this->storage->getSelectedCount() == 1) {
            emit oneSelected();
        } else if (this->storage->getSelectedCount() > 1) {
            emit manySelected();
        }

        updateMinSize();
        update();
    }

    if (event->key() == Qt::Key_Delete) {
        DeleteCommand *deleteCommand = new DeleteCommand(this->storage);

        std::vector<Shape*> selectedShapes = this->storage->getSelectedShapes();

        this->commandManager->executeCommand(deleteCommand, selectedShapes);

        this->isDragging = false;
        updateMinSize();
        emit noOneSelected();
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
        MoveCommand *moveCommand = new MoveCommand(dx, dy);
        std::vector<Shape*> selectedShapes = this->storage->getSelectedShapes();

        this->commandManager->executeCommand(moveCommand, selectedShapes);
        updateMinSize();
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

        MoveCommand *moveCommand = new MoveCommand(dx, dy);
        std::vector<Shape*> selectedShapes = this->storage->getSelectedShapes();

        this->commandManager->executeCommand(moveCommand, selectedShapes);
        updateMinSize();

        this->previousPressedPoint = event->pos();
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


            std::string type = this->getSelectedShapeToCreate()->getShapeName();
            sq = this->shapeFactory->createShape(type, sizes, *point);

            if (!sq)
                return;

            QRectF sqBox = sq->boundingRect();

            if (!this->isFit(sqBox)) {
                delete sq;
                return;
            }

            sq->changeColor(this->selectedShapeToCreate->getColors()[0]);

            AddCommand* addCmd = new AddCommand(storage);

            this->commandManager->executeCommand(addCmd, {sq});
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
        ChangeColorCommand* ccCommand = new ChangeColorCommand(color);
        std::vector<Shape*> selectedShapes = this->storage->getSelectedShapes();

        this->commandManager->executeCommand(ccCommand, selectedShapes);
    } else {
        this->selectedShapeToCreate->changeColor(color);
    }
}

void PainterWidget::changeShape(std::string shapeName) {
    Point point(0, 0);

    Shape* shape = this->shapeFactory->createShape(shapeName, this->shapeFactory->getDefaultSizes(shapeName), point);
    auto* prShape = dynamic_cast<PrimitiveShape*>(shape);

    if (!prShape) {
        delete shape;
        return;
    }

    storage->deselectAll();

    delete selectedShapeToCreate;
    selectedShapeToCreate = prShape;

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

    commandManager->executeCommand(new GroupCommand(storage), {});

    emit oneSelected();
    setFocus();
}

void PainterWidget::setFactory(EditorShapeFactory *shapeFactory) {
    this->shapeFactory = shapeFactory;
}

void PainterWidget::ungroup() {
    commandManager->executeCommand(new UngroupCommand(storage), this->storage->getSelectedShapes());

    emit manySelected();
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


        ChangeSizeCommand* csCommand = new ChangeSizeCommand(sizesNums);
        commandManager->executeCommand(csCommand, {prShape});

        if (!this->isFit(this->storage->getSelectedShape()->boundingRect())) {
            commandManager->undoCommand();

            emit this->shapeSizeReseted();
        }

        updateMinSize();
    }
}

void PainterWidget::save(std::ofstream &file) {
    this->storage->save(file);
}

PainterWidget::~PainterWidget() {
    delete this->selectedShapeToCreate;
    delete this->clickedPoint;
}
