#ifndef COMMAND_FACTORY_HPP
#define COMMAND_FACTORY_HPP

#include "parser.hpp"
#include "presentation.hpp"
#include <memory>
#include <functional>

// Command interface with undo support
class ICommand {
protected:
    Presentation* m_presentation;

public:
    ICommand(Presentation* pres) : m_presentation(pres) {}
    virtual ~ICommand() {}

    virtual bool execute() = 0;
    virtual void undo() = 0;
    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;
};

// Concrete command classes
class AddSlideCommand : public ICommand {
private:
    enum Position { FRONT, MIDDLE, BACK };
    Position m_position;
    int m_addedSlideIndex;

public:
    AddSlideCommand(Presentation* pres, const std::string& posStr)
        : ICommand(pres), m_addedSlideIndex(-1) {
        if (posStr == "front") m_position = FRONT;
        else if (posStr == "mid") m_position = MIDDLE;
        else m_position = BACK;
    }

    bool execute() override;
    void undo() override;
    std::string getName() const override { return "AddSlide"; }
    std::string getDescription() const override { return "Add a new slide"; }
};

class DeleteSlideCommand : public ICommand {
private:
    int m_slideIndex;
    Slide m_savedSlide;
    bool m_wasExecuted;

public:
    DeleteSlideCommand(Presentation* pres, int index)
        : ICommand(pres), m_slideIndex(index), m_wasExecuted(false) {
    }

    bool execute() override;
    void undo() override;
    std::string getName() const override { return "DeleteSlide"; }
    std::string getDescription() const override { return "Delete a slide"; }
};

class AddShapeCommand : public ICommand {
private:
    std::string m_shapeType;
    int m_addedShapeIndex;

public:
    AddShapeCommand(Presentation* pres, const std::string& type)
        : ICommand(pres), m_shapeType(type), m_addedShapeIndex(-1) {
    }

    bool execute() override;
    void undo() override;
    std::string getName() const override { return "AddShape"; }
    std::string getDescription() const override { return "Add a shape"; }
};

// Command factory
class CommandFactory {
private:
    Presentation* m_presentation;

public:
    CommandFactory(Presentation* pres) : m_presentation(pres) {}

    std::unique_ptr<ICommand> createCommand(const Command& cmd);
};

#endif
