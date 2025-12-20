#include "CommandFactory.hpp"
#include <cstdlib>
#include <iostream>

// AddSlideCommand implementation
bool AddSlideCommand::execute() {
    Slide newSlide;
    newSlide.title = "New Slide";

    switch (m_position) {
    case FRONT:
        m_presentation->slides.insert(m_presentation->slides.begin(), newSlide);
        m_addedSlideIndex = 0;
        m_presentation->currentSlide = 0;
        std::cout << "Added slide at front. Total: " << m_presentation->slides.size() << "\n";
        break;

    case MIDDLE: {
        size_t pos = m_presentation->slides.size() / 2;
        m_presentation->slides.insert(m_presentation->slides.begin() + pos, newSlide);
        m_addedSlideIndex = (int)pos;
        m_presentation->currentSlide = (int)pos;
        std::cout << "Added slide in middle. Total: " << m_presentation->slides.size() << "\n";
        break;
    }

    case BACK:
        m_presentation->slides.push_back(newSlide);
        m_addedSlideIndex = (int)m_presentation->slides.size() - 1;
        m_presentation->currentSlide = m_addedSlideIndex;
        std::cout << "Added slide at back. Total: " << m_presentation->slides.size() << "\n";
        break;
    }

    return true;
}

void AddSlideCommand::undo() {
    if (m_addedSlideIndex >= 0 && m_addedSlideIndex < (int)m_presentation->slides.size()) {
        m_presentation->slides.erase(m_presentation->slides.begin() + m_addedSlideIndex);

        if (m_presentation->slides.empty()) {
            m_presentation->currentSlide = -1;
        }
        else if (m_presentation->currentSlide >= (int)m_presentation->slides.size()) {
            m_presentation->currentSlide = (int)m_presentation->slides.size() - 1;
        }

        std::cout << "Undone: Removed slide at index " << m_addedSlideIndex << "\n";
    }
}

// DeleteSlideCommand implementation
bool DeleteSlideCommand::execute() {
    if (m_slideIndex < 0 || m_slideIndex >= (int)m_presentation->slides.size()) {
        std::cerr << "Error: Invalid slide index " << m_slideIndex << "\n";
        return false;
    }

    m_savedSlide = m_presentation->slides[m_slideIndex];
    m_presentation->slides.erase(m_presentation->slides.begin() + m_slideIndex);
    m_wasExecuted = true;

    if (m_presentation->slides.empty()) {
        m_presentation->currentSlide = -1;
    }
    else if (m_presentation->currentSlide >= (int)m_presentation->slides.size()) {
        m_presentation->currentSlide = (int)m_presentation->slides.size() - 1;
    }

    std::cout << "Deleted slide " << m_slideIndex << ". Remaining: " << m_presentation->slides.size() << "\n";
    return true;
}

void DeleteSlideCommand::undo() {
    if (m_wasExecuted) {
        m_presentation->slides.insert(m_presentation->slides.begin() + m_slideIndex, m_savedSlide);
        m_presentation->currentSlide = m_slideIndex;
        std::cout << "Undone: Restored slide at index " << m_slideIndex << "\n";
    }
}

// AddShapeCommand implementation
bool AddShapeCommand::execute() {
    if (m_presentation->currentSlide < 0) {
        std::cerr << "Error: No slide selected\n";
        return false;
    }

    m_presentation->slides[m_presentation->currentSlide].shapes.push_back(m_shapeType);
    m_addedShapeIndex = (int)m_presentation->slides[m_presentation->currentSlide].shapes.size() - 1;

    std::cout << "Added " << m_shapeType << " to slide " << m_presentation->currentSlide << "\n";
    return true;
}

void AddShapeCommand::undo() {
    if (m_addedShapeIndex >= 0 &&
        m_presentation->currentSlide >= 0 &&
        m_addedShapeIndex < (int)m_presentation->slides[m_presentation->currentSlide].shapes.size()) {

        m_presentation->slides[m_presentation->currentSlide].shapes.erase(
            m_presentation->slides[m_presentation->currentSlide].shapes.begin() + m_addedShapeIndex);

        std::cout << "Undone: Removed shape at index " << m_addedShapeIndex << "\n";
    }
}

// AddTextCommand class
class AddTextCommand : public ICommand {
private:
    std::string m_text;
    int m_slideIndex;

public:
    AddTextCommand(Presentation* pres, const std::string& text)
        : ICommand(pres), m_text(text), m_slideIndex(pres->currentSlide) {
    }

    bool execute() override {
        if (m_slideIndex < 0 || m_slideIndex >= (int)m_presentation->slides.size()) {
            return false;
        }
        m_presentation->slides[m_slideIndex].textBlocks.push_back(m_text);
        std::cout << "Added text to slide " << m_slideIndex << "\n";
        return true;
    }

    void undo() override {
        if (m_slideIndex >= 0 && m_slideIndex < (int)m_presentation->slides.size()) {
            if (!m_presentation->slides[m_slideIndex].textBlocks.empty()) {
                m_presentation->slides[m_slideIndex].textBlocks.pop_back();
                std::cout << "Undone: Removed text from slide " << m_slideIndex << "\n";
            }
        }
    }

    std::string getName() const override { return "AddText"; }
    std::string getDescription() const override { return "Add text block"; }
};

// AddImageCommand class
class AddImageCommand : public ICommand {
private:
    std::string m_imagePath;
    int m_slideIndex;

public:
    AddImageCommand(Presentation* pres, const std::string& path)
        : ICommand(pres), m_imagePath(path), m_slideIndex(pres->currentSlide) {
    }

    bool execute() override {
        if (m_slideIndex < 0 || m_slideIndex >= (int)m_presentation->slides.size()) {
            return false;
        }
        m_presentation->slides[m_slideIndex].images.push_back(m_imagePath);
        std::cout << "Added image to slide " << m_slideIndex << "\n";
        return true;
    }

    void undo() override {
        if (m_slideIndex >= 0 && m_slideIndex < (int)m_presentation->slides.size()) {
            if (!m_presentation->slides[m_slideIndex].images.empty()) {
                m_presentation->slides[m_slideIndex].images.pop_back();
                std::cout << "Undone: Removed image from slide " << m_slideIndex << "\n";
            }
        }
    }

    std::string getName() const override { return "AddImage"; }
    std::string getDescription() const override { return "Add image"; }
};

// CommandFactory::createCommand - THE FIX!
std::unique_ptr<ICommand> CommandFactory::createCommand(const Command& cmd) {
    if (cmd.name == "add_slide_front") {
        return std::make_unique<AddSlideCommand>(m_presentation, "front");
    }
    else if (cmd.name == "add_slide_mid") {
        return std::make_unique<AddSlideCommand>(m_presentation, "mid");
    }
    else if (cmd.name == "add_slide_back") {
        return std::make_unique<AddSlideCommand>(m_presentation, "back");
    }
    else if (cmd.name == "delete_slide" && !cmd.args.empty()) {
        int index = std::atoi(cmd.args[0].c_str());
        return std::make_unique<DeleteSlideCommand>(m_presentation, index);
    }
    else if (cmd.name == "add_shape" && !cmd.args.empty()) {
        return std::make_unique<AddShapeCommand>(m_presentation, cmd.args[0]);
    }
    else if (cmd.name == "add_text" && !cmd.args.empty()) {
        return std::make_unique<AddTextCommand>(m_presentation, cmd.args[0]);
    }
    else if (cmd.name == "add_image" && !cmd.args.empty()) {
        return std::make_unique<AddImageCommand>(m_presentation, cmd.args[0]);
    }

    // Return nullptr for commands without undo support
    return nullptr;
}
