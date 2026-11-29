
#ifndef OOP_LAB_6_UNGROUPCOMMAND_H
#define OOP_LAB_6_UNGROUPCOMMAND_H
#include "classes/Commands/Command/Command.h"
#include "classes/Group/Group.h"
#include "classes/Storage/Storage.h"

struct GroupState {
    Group* group;
    std::vector<Shape*> shapes;
};

class UngroupCommand: public Command{
private:
    Storage* storage;
    std::vector<GroupState> states;
public:
    UngroupCommand(Storage* storage);

    void execute(std::vector<Shape *> selection) override;
    void unexecute() override;

    Command* clone() override;

    virtual ~UngroupCommand();
};


#endif //OOP_LAB_6_UNGROUPCOMMAND_H
