#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include "presentation.hpp"
#include "tokenizer.hpp"
#include "parser.hpp"
#include "semantic.hpp"
#include "executor.hpp"
#include "CommandFactory.hpp"
#include <stack>
#include <memory>

class Controller {
private:
    Presentation m_presentation;
    std::stack<std::unique_ptr<ICommand>> m_undoStack;
    std::stack<std::unique_ptr<ICommand>> m_redoStack;
    CommandFactory m_commandFactory;
    bool m_running;

public:
    Controller() : m_commandFactory(&m_presentation), m_running(false) {}

    void run();
    void processInput(const std::string& input);
    void executeCommand(std::unique_ptr<ICommand> command);

    void undo();
    void redo();
    void showHelp() const;
    void showWelcome() const;

    Presentation& getPresentation() { return m_presentation; }

private:
    void clearRedoStack();
};

#endif

