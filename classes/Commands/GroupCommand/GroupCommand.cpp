
#include "GroupCommand.h"

#include "classes/Group/Group.h"

GroupCommand::GroupCommand(Storage* storage): storage(storage) {}

void GroupCommand::execute(std::vector<Shape *> selection) {
    Shape* shape = this->storage->makeGroup();

    this->selection = { shape };
}

void GroupCommand::unexecute() {
    Group* group = dynamic_cast<Group*>(selection[0]);

    if (!group)
        return;

    storage->extractExact(group);

    for (auto* shape : group->extractShapes()) {
        storage->add(shape);
        shape->select();
    }

    delete group;
    selection.clear();
}

Command* GroupCommand::clone() {
    return new GroupCommand(this->storage);
}

GroupCommand::~GroupCommand() {}
