
#include "MoveCommand.h"

MoveCommand::MoveCommand(int dx, int dy): dx(dx), dy(dy) {}

void MoveCommand::execute(std::vector<Shape *> selection) {
    this->selection = selection;

    for (auto& shape : selection) {
        shape->move(dx, dy);
    }
};

void MoveCommand::unexecute() {
    for (auto& shape : selection) {
        shape->move(-dx, -dy);
    }

    this->selection.clear();
}

Command* MoveCommand::clone() {
    return new MoveCommand(dx, dy);
}