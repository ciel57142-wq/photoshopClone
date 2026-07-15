#pragma once
#include <QString>

class Command {
public:
    virtual ~Command() = default;
    virtual void redo() = 0;
    virtual void undo() = 0;
    virtual QString text() const = 0;
};
