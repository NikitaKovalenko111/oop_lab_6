
#include "ChangeSizeCommand.h"

#include "classes/PrimitiveShape/PrimitiveShape.h"

ChangeSizeCommand::ChangeSizeCommand(std::vector<float> sizes): sizes(sizes) {}

void ChangeSizeCommand::execute(std::vector<Shape *> selection) {
    this->selection = selection;

    for (auto& shape : selection) {
        PrimitiveShape* prShape = dynamic_cast<PrimitiveShape*>(shape);
        this->oldSizes.resize(this->sizes.size());

        if (prShape) {
            for (int i = 0; i < this->oldSizes.size(); i++) {
                oldSizes[i] = prShape->getSizes()[i].getSize();
            }

            prShape->changeSize(sizes);
        }
    }
}

void ChangeSizeCommand::unexecute() {
    for (auto& shape : selection) {
        PrimitiveShape* prShape = dynamic_cast<PrimitiveShape*>(shape);

        if (prShape) {
            prShape->changeSize(this->oldSizes);
        }
    }

    this->selection.clear();
    this->oldSizes.clear();
}

Command *ChangeSizeCommand::clone() {
    return new ChangeSizeCommand(this->sizes);
}
