
#include "GroupCommand.h"

#include "classes/Group/Group.h"

GroupCommand::GroupCommand(Storage* storage): storage(storage) {}

void GroupCommand::execute(std::vector<Shape *> selection) {
    Shape* shape = this->storage->makeGroup();

    this->selection = { shape };
}

void GroupCommand::unexecute() {
    this->storage->extractExact(this->selection[0]);

    Group* group = dynamic_cast<Group*>(this->selection[0]);

    if (group) {
        for (auto& shape : group->getShapes()) {
            this->storage->add(shape);
        }
    }
}

Command* GroupCommand::clone() {
    return new GroupCommand(this->storage);
}

GroupCommand::~GroupCommand() {}
