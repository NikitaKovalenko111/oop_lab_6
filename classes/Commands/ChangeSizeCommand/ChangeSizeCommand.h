//
// Created by nikit on 11/29/2026.
//

#ifndef OOP_LAB_6_CHANGESIZECOMMAND_H
#define OOP_LAB_6_CHANGESIZECOMMAND_H
#include "classes/Commands/Command/Command.h"


class ChangeSizeCommand: public Command {
private:
    std::vector<Shape*> selection;
    std::vector<float> sizes;
    std::vector<float> oldSizes;
public:
    ChangeSizeCommand(std::vector<float> sizes);

    void execute(std::vector<Shape *> selection) override;
    void unexecute() override;

    Command* clone() override;

    ~ChangeSizeCommand() = default;
};


#endif //OOP_LAB_6_CHANGESIZECOMMAND_H
