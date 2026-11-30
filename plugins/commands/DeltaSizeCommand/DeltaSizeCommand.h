
#ifndef OOP_LAB_6_DELTASIZECOMMAND_H
#define OOP_LAB_6_DELTASIZECOMMAND_H
#include "core/Command/Command.h"
#include "core/Shape/Shape.h"


class DeltaSizeCommand: public Command {
private:
    std::vector<Shape*> selection;
    int delta;
public:
    DeltaSizeCommand(int delta);

    void execute(std::vector<Shape*> selection) override;
    void unexecute() override;

    Command* clone() override;

    ~DeltaSizeCommand() = default;
};


#endif //OOP_LAB_6_DELTASIZECOMMAND_H