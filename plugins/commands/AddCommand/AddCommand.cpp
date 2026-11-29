
#include "AddCommand.h"

AddCommand::AddCommand(Storage* storage): storage(storage) {}

void AddCommand::execute(std::vector<Shape*> selection) {
    this->selection = selection;

    if (this->selection.size() > 0) {
        for (auto& shape: this->selection) {
            this->storage->add(shape);
        }
    }
}

void AddCommand::unexecute() {
    if (this->selection.size() > 0) {
        for (auto& shape: this->selection) {
            this->storage->extractExact(shape);

            delete shape;
        }
    }

    this->selection.clear();
}

Command *AddCommand::clone() {
    return new AddCommand(this->storage);
}
