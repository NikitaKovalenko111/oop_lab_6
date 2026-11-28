
#ifndef OOP_LAB_6_DRAWCOMMAND_H
#define OOP_LAB_6_DRAWCOMMAND_H
#include "classes/Commands/Command/Command.h"
#include "classes/Storage/Storage.h"


class AddCommand: public Command {
private:
    Shape* selection = nullptr;
    Storage* storage;
public:
    AddCommand(Storage* storage);

    virtual void execute(Shape *selection);
    virtual void unexecute();

    virtual Command *clone();
    virtual ~AddCommand() = default;
};


#endif //OOP_LAB_6_DRAWCOMMAND_H
