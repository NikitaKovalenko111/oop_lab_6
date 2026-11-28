
#include "AddCommand.h"

AddCommand::AddCommand(Storage* storage): storage(storage) {}

void AddCommand::execute(Shape* shape) {
    this->selection = shape;

    if (this->selection) {
        this->storage->add(shape);
    }
}

void AddCommand::unexecute() {
    if (this->selection) {
        this->storage->extractExact(this->selection);

        delete this->selection;
    }
}

Command *AddCommand::clone() {
    return new AddCommand(this->storage);
}
