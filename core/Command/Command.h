
#ifndef OOP_LAB_6_COMMAND_H
#define OOP_LAB_6_COMMAND_H
#include "core/Shape/Shape.h"
#include <vector>


class Command {
public:
    virtual void execute(std::vector<Shape*> selection) = 0;
    virtual void unexecute() = 0;

    virtual Command* clone() = 0;
    virtual ~Command() {}
};


#endif //OOP_LAB_6_COMMAND_H
