
#include "DeltaSizeCommand.h"

DeltaSizeCommand::DeltaSizeCommand(int delta): delta(delta) {}

void DeltaSizeCommand::execute(std::vector<Shape *> selection) {
    this->selection = selection;

    for (auto& shape : this->selection) {
        shape->deltaSize(this->delta);
    }
}

void DeltaSizeCommand::unexecute() {
    for (auto& shape : this->selection) {
        shape->deltaSize(-this->delta);
    }

    this->selection.clear();
}

Command *DeltaSizeCommand::clone() {
    return new DeltaSizeCommand(this->delta);
}
