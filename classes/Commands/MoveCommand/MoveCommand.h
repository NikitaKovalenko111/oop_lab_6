
#ifndef OOP_LAB_6_MOVECOMMAND_H
#define OOP_LAB_6_MOVECOMMAND_H
#include "classes/Commands/Command/Command.h"
#include "classes/Storage/Storage.h"


class MoveCommand: public Command {
private:
    int dx, dy;
    std::vector<Shape*> selection;
public:
    MoveCommand(int dx, int dy);

    void execute(std::vector<Shape *> selection) override;
    void unexecute() override;

    Command* clone() override;

    virtual ~MoveCommand() = default;
};


#endif //OOP_LAB_6_MOVECOMMAND_H
