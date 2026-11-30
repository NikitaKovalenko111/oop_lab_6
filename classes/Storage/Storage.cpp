
#include "Storage.h"
#include <algorithm>
#include <functional>

#include <stack>

#include "classes/Group/Group.h"
#include "core/PrimitiveShape/PrimitiveShape.h"

#include <fstream>

#include "classes/EditorShapeFactory/EditorShapeFactory.h"

Storage::Storage() {
    std::vector<Shape *> shapes;

    this->storage = shapes;
}

bool Storage::isEmpty() {
    return this->storage.size() == 0;
}

bool Storage::hasOverlap(Point &pos) {
    for (int i = 0; i < this->storage.size(); i++) {
        if (this->storage[i]->isClicked(pos)) {
            return true;
        }
    }

    return false;
}

void Storage::deltaSize(int delta) {
    for (auto& shape : this->storage) {
        if (!shape->getIsSelected()) {
            continue;
        }

        shape->deltaSize(delta);
    }
}

void Storage::save(std::ofstream &file) {
    file << this->storage.size() << "\n";

    for (auto& shape : this->storage) {
        shape->save(file, 0);
    }
}

int Storage::size() {
    return this->storage.size();
}

Shape* Storage::getByIdx(int idx) {
    return this->storage[idx];
}

int Storage::getSelectedCount() {
    int c = 0;

    for (int i = 0; i < this->storage.size(); i++) {
        if (this->storage[i]->getIsSelected()) {
            c += 1;
        }
    }

    return c;
}

void Storage::add(Shape *shape) {
    this->storage.push_back(shape);
}

void Storage::draw(QPainter &painter) {
    for (int i = 0; i < this->storage.size(); i++) {
        painter.save();

        this->storage[i]->draw(painter);
        this->storage[i]->drawSelection(painter);

        painter.restore();
    }
}

void Storage::toggleSelection(Point &pos) {
    for (int i = this->storage.size()-1; i >= 0; i--) {
        if (this->storage[i]->isClicked(pos)) {
            if (this->storage[i]->getIsSelected()) {
                this->storage[i]->deselect();
            } else {
                this->storage[i]->select();
            }

            break;
        }
    }
}

bool Storage::isSelectedAt(Point& pos) {
    for (int i = storage.size() - 1; i >= 0; i--) {
        if (storage[i]->isClicked(pos)) {
            return storage[i]->getIsSelected();
        }
    }

    return false;
}

void Storage::deselectAll() {
    for (int i = 0; i < this->storage.size(); i++) {
        this->storage[i]->deselect();
    }
}

void Storage::removeSelected(bool forGroup) {
    std::vector<int> idxs;

    for (int i = 0; i < this->storage.size(); i++) {
        if (this->storage[i]->getIsSelected()) {
            idxs.push_back(i);
        }
    }

    std::sort(idxs.begin(), idxs.end(), std::greater<int>());

    for (int i = 0; i < idxs.size(); i++) {
        if (!forGroup) {
            delete this->storage[idxs[i]];
        }

        this->storage.erase(this->storage.begin() + idxs[i]);
    }
}

void Storage::moveSelected(int dx, int dy) {
    for (int i = 0; i < this->storage.size(); i++) {
        if (this->storage[i]->getIsSelected()) {
            this->storage[i]->move(dx, dy);
        }
    }
}

std::optional<QRectF> Storage::boundingRect() {
    std::optional<QRectF> result;

    for (Shape* shape : storage) {
        if (!shape->getIsSelected())
            continue;

        if (!result) {
            result = shape->boundingRect();
        } else {
            result = result->united(shape->boundingRect());
        }
    }

    return result;
}

void Storage::changeSelectedColor(QColor color) {
    for (int i = 0; i < this->storage.size(); i++) {
        if (this->storage[i]->getIsSelected()) {
            this->storage[i]->changeColor(color);
        }
    }
}

Shape* Storage::getSelectedShape() {
    if (this->getSelectedCount() > 1 || this->getSelectedCount() == 0) {
        return nullptr;
    }

    for (int i = 0; i < this->storage.size(); i++) {
        if (this->storage[i]->getIsSelected()) {
            return this->storage[i];
        }
    }

    return nullptr;
}

Shape* Storage::makeGroup() {
    if (getSelectedCount() < 2)
        return nullptr;

    Group* group = new Group();

    for (auto shape : storage) {
        if (shape->getIsSelected()) {
            group->addShape(shape);
        }
    }

    removeSelected(true);

    group->deselectChildren();
    group->select();

    add(group);

    return group;
}

void Storage::ungroup() {
    std::vector<Group*> groupsToRemove;
    std::vector<Shape*> shapesToAdd;

    for (auto& shape: storage) {
        if (shape->getIsSelected()) {
            Group* group = dynamic_cast<Group*>(shape);

            if (group) {
                std::vector<Shape*> shapes = group->extractShapes();

                for (int i = 0; i < shapes.size(); i++) {
                    shapesToAdd.push_back(shapes[i]);
                }

                groupsToRemove.push_back(group);
            }
        }
    }

    for (auto& group : groupsToRemove) {
        this->extractExact(group);

        delete group;
    }

    for (auto& shape : shapesToAdd) {
        this->add(shape);
        shape->select();
    }
}

void Storage::extractExact(Shape *shape) {
    for (int i = 0; i < this->storage.size(); i++) {
        if (storage[i] == shape) {
            this->storage.erase(this->storage.begin() + i);

            return;
        }
    }
}

void Storage::changeSize(Shape *shape, std::vector<float> sizes) {
    PrimitiveShape* prShape = dynamic_cast<PrimitiveShape*>(shape);

    if (prShape) {
        prShape->changeSize(sizes);
    }
}

void Storage::load(std::ifstream &file, ShapeFactory& factory) {
    this->clear();

    int count;

    if (!(file >> count) || count < 0) {
        file.setstate(std::ios::failbit);
        return;
    }

    for (int i = 0; i < count; i++) {
        Shape* shape;
        std::string type;

        file >> type;

        shape = factory.loadShape(type, file);

        if (!shape)
            return;

        this->add(shape);
    }
}

std::vector<Shape*> Storage::getSelectedShapes() {
    std::vector<Shape*> shapes;

    for (int i = 0; i < this->storage.size(); i++) {
        if (this->storage[i]->getIsSelected()) {
            shapes.push_back(this->storage[i]);
        }
    }

    return shapes;
}

Shape *Storage::getAt(int idx) {
    return this->storage[idx];
}

int Storage::getSize() {
    return this->storage.size();
}

void Storage::clear() {
    for (int i = 0; i < this->storage.size(); i++) {
        delete this->storage[i];
    }

    storage.clear();
}

Storage::~Storage() {
    for (int i = 0; i < this->storage.size(); i++) {
        delete this->storage[i];
    }
}
