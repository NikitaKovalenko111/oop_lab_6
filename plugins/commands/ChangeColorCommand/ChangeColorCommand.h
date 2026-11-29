//
// Created by nikit on 11/29/2026.
//

#ifndef OOP_LAB_6_CHANGECOLORCOMMAND_H
#define OOP_LAB_6_CHANGECOLORCOMMAND_H
#include <vector>

#include "core/Command/Command.h"
#include "core/Shape/Shape.h"


class ChangeColorCommand: public Command {
private:
    std::vector<Shape*> selection;
    std::vector<QColor> prevColors;
    QColor color;
public:
    ChangeColorCommand(QColor color);

    void execute(std::vector<Shape *> selection) override;
    void unexecute() override;

    Command* clone() override;

    ~ChangeColorCommand() = default;
};


#endif //OOP_LAB_6_CHANGECOLORCOMMAND_H
