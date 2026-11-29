
#include "ChangeColorCommand.h"

#include "classes/Group/Group.h"
#include "classes/PrimitiveShape/PrimitiveShape.h"

ChangeColorCommand::ChangeColorCommand(QColor color) : color(color) {}

void ChangeColorCommand::execute(std::vector<Shape *> selection) {
    this->selection = selection;

    for (auto& shape : selection) {
        std::vector<QColor> shapeColors = shape->getColors();

        for (auto& color : shapeColors) {
            this->prevColors.push_back(color);
        }

        shape->changeColor(this->color);
    }
}

void ChangeColorCommand::unexecute() {
    for (int i = 0; i < prevColors.size(); i++) {
        Group* group = dynamic_cast<Group*>(this->selection.at(i));

        if (group) {
            std::vector<Shape*> shapes = group->getShapes();

            for (auto& shape : shapes) {
                shape->changeColor(prevColors[i]);
                i++;
            }

            continue;
        }

        this->selection.at(i)->changeColor(prevColors[i]);
    }

    this->selection.clear();
    this->prevColors.clear();
}

Command *ChangeColorCommand::clone() {
    return new ChangeColorCommand(this->color);
}
