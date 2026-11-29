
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
    std::size_t index = 0;

    for (auto* shape : selection) {
        shape->setColors(prevColors, index);
    }

    selection.clear();
    prevColors.clear();
}

Command *ChangeColorCommand::clone() {
    return new ChangeColorCommand(this->color);
}
