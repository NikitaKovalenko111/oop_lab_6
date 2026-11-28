//
// Created by nikit on 11/28/2026.
//

#ifndef OOP_LAB_6_DELETECOMMAND_H
#define OOP_LAB_6_DELETECOMMAND_H
#include <vector>

#include "classes/Commands/Command/Command.h"
#include "classes/Shape/Shape.h"
#include "classes/Storage/Storage.h"


class DeleteCommand: public Command {
private:
    std::vector<Shape*> selection;
    Storage* storage;
public:
    DeleteCommand(Storage* storage);

    virtual void execute(std::vector<Shape*> selection);
    virtual void unexecute();
    
    virtual Command* clone();
    virtual ~DeleteCommand() = default;
};


#endif //OOP_LAB_6_DELETECOMMAND_H
