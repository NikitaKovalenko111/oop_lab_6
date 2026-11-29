
#ifndef OOP_LAB_6_GROUPCOMMAND_H
#define OOP_LAB_6_GROUPCOMMAND_H
#include "classes/Commands/Command/Command.h"
#include "classes/Storage/Storage.h"


class GroupCommand: public Command {
private:
    Storage* storage;
    std::vector<Shape*> selection;
public:
    GroupCommand(Storage* storage);

    void execute(std::vector<Shape *> selection) override;
    void unexecute() override;

    Command* clone() override;

    virtual ~GroupCommand();
};


#endif //OOP_LAB_6_GROUPCOMMAND_H
