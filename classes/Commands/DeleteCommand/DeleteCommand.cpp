
#include "DeleteCommand.h"

DeleteCommand::DeleteCommand(Storage* storage): storage(storage) {}

void DeleteCommand::execute(std::vector<Shape *> selection) {
    this->selection = selection;

    for (auto& shape : this->selection) {
        this->storage->extractExact(shape);
    }
}

void DeleteCommand::unexecute() {
    for (auto& shape : this->selection) {
        this->storage->add(shape);
    }

    this->selection.clear();
}

Command *DeleteCommand::clone() {
    return new DeleteCommand(this->storage);
}

DeleteCommand::~DeleteCommand() {
    for (auto& shape : selection) {
        delete shape;
    }
}
