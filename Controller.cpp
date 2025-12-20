#include "Controller.hpp"
#include <iostream>
#include <algorithm>

void Controller::run() {
    m_running = true;
    showWelcome();

    std::string line;
    while (m_running) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;

        if (line == "quit" || line == "exit") {
            m_running = false;
            break;
        }

        if (line.empty()) continue;

        // Built-in commands
        if (line == "help" || line == "?") {
            showHelp();
            continue;
        }

        if (line == "undo") {
            undo();
            continue;
        }

        if (line == "redo") {
            redo();
            continue;
        }

        if (line == "clear" || line == "cls") {
#ifdef _WIN32
            system("cls");
#else
            system("clear");
#endif
            continue;
        }

        processInput(line);
    }

    std::cout << "Program exited.\n";
}

void Controller::processInput(const std::string& input) {
    try {
        // Tokenize
        auto tokens = tokenize(input);

        // Parse
        Command cmd = parse(tokens);

        // Semantic check
        if (!checkSemantics(cmd, m_presentation)) {
            return;
        }

        // Try to create command object (for undo/redo support)
        auto commandObj = m_commandFactory.createCommand(cmd);

        if (commandObj) {
            // Execute through command pattern
            executeCommand(std::move(commandObj));
        }
        else {
            // Fallback to direct execution for commands without undo support
            execute(cmd, m_presentation);
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

void Controller::executeCommand(std::unique_ptr<ICommand> command) {
    if (command->execute()) {
        m_undoStack.push(std::move(command));
        clearRedoStack();
    }
}

void Controller::undo() {
    if (m_undoStack.empty()) {
        std::cout << "Nothing to undo\n";
        return;
    }

    auto cmd = std::move(m_undoStack.top());
    m_undoStack.pop();

    cmd->undo();
    m_redoStack.push(std::move(cmd));
}

void Controller::redo() {
    if (m_redoStack.empty()) {
        std::cout << "Nothing to redo\n";
        return;
    }

    auto cmd = std::move(m_redoStack.top());
    m_redoStack.pop();

    cmd->execute();
    m_undoStack.push(std::move(cmd));
}

void Controller::clearRedoStack() {
    while (!m_redoStack.empty()) {
        m_redoStack.pop();
    }
}

void Controller::showWelcome() const {
    std::cout << "\n";
    std::cout << "---------------------------------------------\n";
    std::cout << "|     PowerPoint CLI Application v2.0       |\n";
    std::cout << "---------------------------------------------\n";
    std::cout << "\nEnhanced with undo/redo and command pattern\n";
    std::cout << "Type 'help' for available commands\n\n";
}

void Controller::showHelp() const {
    std::cout << "\n=== Available Commands ===\n\n";

    std::cout << "Slide Management:\n";
    std::cout << "  add.slide.fr         - Add slide at front\n";
    std::cout << "  add.slide.mid        - Add slide in middle\n";
    std::cout << "  add.slide.back       - Add slide at back\n";
    std::cout << "  del.slide <index>    - Delete slide at index\n";
    std::cout << "  sw <index>           - Switch to slide\n";
    std::cout << "  reorder <i> <j>      - Swap slides i and j\n\n";

    std::cout << "Text Operations:\n";
    std::cout << "  add.txt <text>       - Add text to current slide\n";
    std::cout << "  del.txt              - Delete last text block\n";
    std::cout << "  font.txt <name>      - Set font\n";
    std::cout << "  color.txt <color>    - Set text color\n";
    std::cout << "  size.txt <size>      - Set text size\n\n";

    std::cout << "Image Operations:\n";
    std::cout << "  add.img <path>       - Add image\n";
    std::cout << "  del.img <index>      - Delete image\n\n";

    std::cout << "Shape Operations:\n";
    std::cout << "  add.shape <type>     - Add shape (rectangle/ellipse/triangle)\n";
    std::cout << "  del.shape <index>    - Delete shape\n";
    std::cout << "  color.shape <color>  - Set shape color\n";
    std::cout << "  size.shape <size>    - Set shape size\n\n";

    std::cout << "Animation:\n";
    std::cout << "  add.trans <type>     - Add transition\n";
    std::cout << "  add.anim <type>      - Add animation\n\n";

    std::cout << "General:\n";
    std::cout << "  fetch                - Show presentation state\n";
    std::cout << "  draw                 - Visualize current slide\n";     
    std::cout << "  draw <index>         - Visualize specific slide\n";    
    std::cout << "  undo                 - Undo last command\n";
    std::cout << "  redo                 - Redo last undone command\n";
    std::cout << "  clear/cls            - Clear screen\n";
    std::cout << "  help or ?            - Show this help\n";
    std::cout << "  quit/exit            - Exit application\n\n";
}
