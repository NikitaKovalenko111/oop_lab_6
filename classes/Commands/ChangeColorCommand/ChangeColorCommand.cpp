
#include "ChangeColorCommand.h"

#include "classes/PrimitiveShape/PrimitiveShape.h"

ChangeColorCommand::ChangeColorCommand(QColor color) : color(color) {}

void ChangeColorCommand::execute(std::vector<Shape *> selection) {
    this->selection = selection;

    for (auto& shape : selection) {
        PrimitiveShape* prsh = dynamic_cast<PrimitiveShape*>(shape);

        if (prsh) {
            this->prevColors.push_back(prsh->getColor());
            prsh->changeColor(this->color);
        }
    }
}

void ChangeColorCommand::unexecute() {
    for (int i = 0; i < prevColors.size(); i++) {
        PrimitiveShape* prsh = dynamic_cast<PrimitiveShape*>(selection[i]);

        if (prsh) {
            prsh->changeColor(prevColors[i]);
        }
    }

    this->selection.clear();
    this->prevColors.clear();
}

Command *ChangeColorCommand::clone() {
    return new ChangeColorCommand(this->color);
}
