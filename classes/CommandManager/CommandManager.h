
#ifndef OOP_LAB_6_COMMANDMANAGER_H
#define OOP_LAB_6_COMMANDMANAGER_H
#include <stack>
#include <functional>

#include "core/Command/Command.h"


class CommandManager {
private:
    std::stack<Command*> history;
    std::function<void()> update;
public:
    CommandManager() = default;

    void executeCommand(Command* command, std::vector<Shape*> selection);
    void undoCommand();

    void clearHistory();

    void setUpdateFunction(std::function<void()> callback);

    ~CommandManager();
};


#endif //OOP_LAB_6_COMMANDMANAGER_H
