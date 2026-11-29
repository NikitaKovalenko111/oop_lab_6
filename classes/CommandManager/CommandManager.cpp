
#include "CommandManager.h"
#include <utility>

void CommandManager::setUpdateFunction(std::function<void()> callback) {
    this->update = std::move(callback);
}

void CommandManager::executeCommand(Command *command, std::vector<Shape*> selection) {
    command->execute(selection);

    this->history.push(command);

    update();
}

void CommandManager::clearHistory() {
    while (!history.empty()) {
        delete history.top();
        history.pop();
    }
}

void CommandManager::undoCommand() {
    if (this->history.empty()) {
        return;
    }

    Command* cmd = this->history.top();

    cmd->unexecute();
    this->history.pop();

    delete cmd;

    update();
}

CommandManager::~CommandManager() {
    this->clearHistory();
}
