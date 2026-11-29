
#include "UngroupCommand.h"

#include "classes/Group/Group.h"

UngroupCommand::UngroupCommand(Storage* storage): storage(storage) {}

void UngroupCommand::execute(std::vector<Shape *> selection) {
    for (auto* shape : selection) {
        Group* group = dynamic_cast<Group*>(shape);

        if (!group)
            continue;

        std::vector<Shape*> shapes = group->extractShapes();

        storage->extractExact(group);

        for (auto* child : shapes) {
            storage->add(child);
            child->select();
        }

        states.push_back({group, shapes});
    }
}

void UngroupCommand::unexecute() {
    for (auto& state : states) {
        for (auto* shape : state.shapes) {
            storage->extractExact(shape);

            state.group->addShape(shape);
            shape->deselect();
        }

        storage->add(state.group);
        state.group->select();
    }

    states.clear();
}

Command* UngroupCommand::clone() {
    return new UngroupCommand(storage);
}

UngroupCommand::~UngroupCommand() {
    for (auto& state : states) {
        delete state.group;
    }
}
