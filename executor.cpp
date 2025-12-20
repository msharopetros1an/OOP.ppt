#include "executor.hpp"
#include "presentation.hpp"
#include <iostream>
#include <algorithm>   
#include <cstdlib>
#include <string>

// Helper function to pad string to specific length
std::string padRight(const std::string& str, size_t length) {
    if (str.length() >= length) {
        return str.substr(0, length);
    }
    return str + std::string(length - str.length(), ' ');
}

// Draw function - creates visual representation of slide
void draw_slide(const Slide& slide, int slideIndex, bool isCurrent) {
    std::cout << "\n";
    std::cout << "+--------------------------------------------------------+\n";

    // Slide header
    std::string header = "  Slide " + std::to_string(slideIndex);
    if (isCurrent) {
        header += " [CURRENT]";
    }
    std::cout << "|" << padRight(header, 56) << "|\n";
    std::cout << "+========================================================+\n";
    std::cout << "|                                                        |\n";

    // Title - centered and bold
    std::string title = slide.title;
    if (title.length() > 50) {
        title = title.substr(0, 47) + "...";
    }
    std::string titleLine = "  " + title;
    std::cout << "|" << padRight(titleLine, 56) << "|\n";
    std::cout << "|                                                        |\n";
    std::cout << "+--------------------------------------------------------+\n";

    // Content area
    bool hasContent = false;

    // Text blocks
    if (!slide.textBlocks.empty()) {
        hasContent = true;
        std::cout << "|  TEXT CONTENT:                                         |\n";
        for (size_t i = 0; i < slide.textBlocks.size(); ++i) {
            std::string text = slide.textBlocks[i];
            if (text.length() > 48) {
                text = text.substr(0, 45) + "...";
            }
            std::string textLine = "    * " + text;
            std::cout << "|" << padRight(textLine, 56) << "|\n";
        }
        std::cout << "|                                                        |\n";
    }

    // Shapes
    if (!slide.shapes.empty()) {
        hasContent = true;
        std::cout << "|  SHAPES:                                               |\n";
        for (size_t i = 0; i < slide.shapes.size(); ++i) {
            std::string shape = slide.shapes[i];

            if (shape == "rectangle" || shape == "rect") {
                std::cout << "|    +-------------+                                     |\n";
                std::cout << "|    |  Rectangle  |                                     |\n";
                std::cout << "|    +-------------+                                     |\n";
            }
            else if (shape == "ellipse" || shape == "circle") {
                std::cout << "|       .-------.                                        |\n";
                std::cout << "|      /  Circle \\                                       |\n";
                std::cout << "|      '-------'                                         |\n";
            }
            else if (shape == "triangle") {
                std::cout << "|          /\\                                            |\n";
                std::cout << "|         /  \\                                           |\n";
                std::cout << "|        /____\\                                          |\n";
            }
            else if (shape == "line") {
                std::cout << "|    ________________________________                    |\n";
            }
            else {
                std::string shapeLine = "    [Shape: " + shape + "]";
                std::cout << "|" << padRight(shapeLine, 56) << "|\n";
            }
        }
        std::cout << "|                                                        |\n";
    }

    // Images
    if (!slide.images.empty()) {
        hasContent = true;
        std::cout << "|  IMAGES:                                               |\n";
        for (size_t i = 0; i < slide.images.size(); ++i) {
            std::string img = slide.images[i];
            // Extract filename from path
            size_t lastSlash = img.find_last_of("/\\");
            if (lastSlash != std::string::npos) {
                img = img.substr(lastSlash + 1);
            }
            if (img.length() > 40) {
                img = "..." + img.substr(img.length() - 37);
            }
            std::string imgLine = "    [IMAGE] " + img;
            std::cout << "|" << padRight(imgLine, 56) << "|\n";
        }
        std::cout << "|                                                        |\n";
    }

    // If no content
    if (!hasContent) {
        std::cout << "|                                                        |\n";
        std::cout << "|              (Empty slide - add content)               |\n";
        std::cout << "|                                                        |\n";
    }

    // Footer with effects
    std::cout << "+--------------------------------------------------------+\n";

    if (slide.transition != "none" || slide.animation != "none") {
        if (slide.transition != "none") {
            std::string transLine = "  Transition: " + slide.transition;
            std::cout << "|" << padRight(transLine, 56) << "|\n";
        }
        if (slide.animation != "none") {
            std::string animLine = "  Animation: " + slide.animation;
            std::cout << "|" << padRight(animLine, 56) << "|\n";
        }
        std::cout << "+--------------------------------------------------------+\n";
    }

    std::cout << "\n";
}

void execute(const Command& cmd, Presentation& state) {
    if (cmd.name == "add_slide_front") {
        Slide s;
        s.title = "New Slide";
        state.slides.insert(state.slides.begin(), s);
        state.currentSlide = 0;
        std::cout << "Added slide at front. Total slides: " << state.slides.size() << "\n";
        return;
    }

    if (cmd.name == "add_slide_mid") {
        Slide s;
        s.title = "New Slide";
        size_t pos = state.slides.size() / 2;
        state.slides.insert(state.slides.begin() + pos, s);
        state.currentSlide = (int)pos;
        std::cout << "Added slide in the middle. Total slides: " << state.slides.size() << "\n";
        return;
    }

    if (cmd.name == "add_slide_back") {
        Slide s;
        s.title = "New Slide";
        state.slides.push_back(s);
        state.currentSlide = (int)state.slides.size() - 1;
        std::cout << "Added slide at back. Total slides: " << state.slides.size() << "\n";
        return;
    }

    if (cmd.name == "delete_slide") {
        if (cmd.args.empty()) { std::cout << "delete_slide: missing argument\n"; return; }
        int idx = std::atoi(cmd.args[0].c_str());
        state.slides.erase(state.slides.begin() + idx);
        if (state.slides.empty()) state.currentSlide = -1;
        else state.currentSlide = 0;
        std::cout << "Deleted slide " << idx << ". Remaining: " << state.slides.size() << "\n";
        return;
    }

    if (cmd.name == "switch_slide") {
        if (cmd.args.empty()) { std::cout << "switch_slide: missing argument\n"; return; }
        int idx = std::atoi(cmd.args[0].c_str());
        state.currentSlide = idx;
        std::cout << "Switched to slide " << idx << "\n";
        return;
    }

    if (cmd.name == "reorder_slides") {
        if (cmd.args.size() < 2) { std::cout << "reorder: missing arguments\n"; return; }
        int a = std::atoi(cmd.args[0].c_str());
        int b = std::atoi(cmd.args[1].c_str());
        std::swap(state.slides[a], state.slides[b]);
        std::cout << "Reordered slides " << a << " and " << b << "\n";
        return;
    }

    if (cmd.name == "add_text") {
        if (state.currentSlide < 0) { std::cout << "No slide selected\n"; return; }
        state.slides[state.currentSlide].textBlocks.push_back(cmd.args[0]);
        std::cout << "Added text to slide " << state.currentSlide << "\n";
        return;
    }

    if (cmd.name == "delete_text") {
        if (state.currentSlide < 0) { std::cout << "No slide selected\n"; return; }
        if (!state.slides[state.currentSlide].textBlocks.empty()) {
            state.slides[state.currentSlide].textBlocks.pop_back();
            std::cout << "Deleted last text block\n";
        }
        else {
            std::cout << "No text blocks to delete\n";
        }
        return;
    }

    if (cmd.name == "font_text") {
        if (state.currentSlide < 0) { std::cout << "No slide selected\n"; return; }
        state.slides[state.currentSlide].font = cmd.args[0];
        std::cout << "Set font on slide " << state.currentSlide << " to " << cmd.args[0] << "\n";
        return;
    }

    if (cmd.name == "add_image") {
        if (state.currentSlide < 0) { std::cout << "No slide selected\n"; return; }
        state.slides[state.currentSlide].images.push_back(cmd.args[0]);
        std::cout << "Added image to slide " << state.currentSlide << "\n";
        return;
    }

    if (cmd.name == "delete_image") {
        if (state.currentSlide < 0) { std::cout << "No slide selected\n"; return; }
        if (cmd.args.empty()) { std::cout << "delete.img: missing index\n"; return; }
        int idx = std::atoi(cmd.args[0].c_str());
        if (idx < 0 || idx >= (int)state.slides[state.currentSlide].images.size()) {
            std::cout << "delete.img: index out of range\n"; return;
        }
        state.slides[state.currentSlide].images.erase(state.slides[state.currentSlide].images.begin() + idx);
        std::cout << "Deleted image " << idx << " from slide " << state.currentSlide << "\n";
        return;
    }

    if (cmd.name == "add_shape") {
        if (state.currentSlide < 0) { std::cout << "No slide selected\n"; return; }
        state.slides[state.currentSlide].shapes.push_back(cmd.args[0]);
        std::cout << "Added shape to slide " << state.currentSlide << "\n";
        return;
    }

    if (cmd.name == "delete_shape") {
        if (state.currentSlide < 0) { std::cout << "No slide selected\n"; return; }
        if (cmd.args.empty()) { std::cout << "del.shape: missing index\n"; return; }
        int idx = std::atoi(cmd.args[0].c_str());
        if (idx < 0 || idx >= (int)state.slides[state.currentSlide].shapes.size()) {
            std::cout << "del.shape: index out of range\n"; return;
        }
        state.slides[state.currentSlide].shapes.erase(state.slides[state.currentSlide].shapes.begin() + idx);
        std::cout << "Deleted shape " << idx << " from slide " << state.currentSlide << "\n";
        return;
    }

    if (cmd.name == "add_transition") {
        if (state.currentSlide < 0) { std::cout << "No slide selected\n"; return; }
        state.slides[state.currentSlide].transition = cmd.args[0];
        std::cout << "Set transition on slide " << state.currentSlide << " to " << cmd.args[0] << "\n";
        return;
    }

    if (cmd.name == "add_animation") {
        if (state.currentSlide < 0) { std::cout << "No slide selected\n"; return; }
        state.slides[state.currentSlide].animation = cmd.args[0];
        std::cout << "Set animation on slide " << state.currentSlide << " to " << cmd.args[0] << "\n";
        return;
    }

    // fetch_state
    if (cmd.name == "fetch_state") {
        std::cout << "\n------------------------------------------\n";
        std::cout << "|       Presentation State                |\n";
        std::cout << "------------------------------------------\n\n";

        std::cout << "Name: " << state.name << "\n";
        std::cout << "Slides: " << state.slides.size() << "\n";
        std::cout << "Current Slide: "
            << (state.currentSlide >= 0 ? std::to_string(state.currentSlide) : "None")
            << "\n";
        std::cout << "Default Font: " << state.font << "\n\n";

        for (size_t i = 0; i < state.slides.size(); ++i) {
            const Slide& sl = state.slides[i];

            std::cout << "-- Slide " << i;
            if ((int)i == state.currentSlide) std::cout << " [CURRENT]";
            std::cout << " -------------------\n";

            std::cout << "| Title: " << sl.title << "\n";
            std::cout << "| Background: " << sl.backgroundColor << "\n";

            if (!sl.textBlocks.empty()) {
                std::cout << "| Text Blocks:\n";
                for (size_t j = 0; j < sl.textBlocks.size(); ++j) {
                    std::cout << "|   [" << j << "] " << sl.textBlocks[j] << "\n";
                }
            }

            if (!sl.shapes.empty()) {
                std::cout << "| Shapes:\n";
                for (size_t j = 0; j < sl.shapes.size(); ++j) {
                    std::cout << "|   [" << j << "] " << sl.shapes[j] << "\n";
                }
            }

            if (!sl.images.empty()) {
                std::cout << "| Images:\n";
                for (size_t j = 0; j < sl.images.size(); ++j) {
                    std::cout << "|   [" << j << "] " << sl.images[j] << "\n";
                }
            }

            if (sl.transition != "none") {
                std::cout << "| Transition: " << sl.transition << "\n";
            }
            if (sl.animation != "none") {
                std::cout << "| Animation: " << sl.animation << "\n";
            }

            std::cout << "-------------------------------------------\n\n";
        }
        return;
    }

    // DRAW COMMAND - Visual representation
    if (cmd.name == "draw") {
        if (state.slides.empty()) {
            std::cout << "\n+--------------------------------------------------------+\n";
            std::cout << "|  No slides to display. Add slides first!              |\n";
            std::cout << "+--------------------------------------------------------+\n";
            return;
        }

        if (!cmd.args.empty()) {
            // Draw specific slide
            int idx = std::atoi(cmd.args[0].c_str());
            if (idx >= 0 && idx < (int)state.slides.size()) {
                draw_slide(state.slides[idx], idx, idx == state.currentSlide);
            }
            else {
                std::cout << "Invalid slide index: " << idx << "\n";
            }
        }
        else {
            // Draw current slide
            if (state.currentSlide >= 0 && state.currentSlide < (int)state.slides.size()) {
                draw_slide(state.slides[state.currentSlide], state.currentSlide, true);
            }
            else {
                std::cout << "No slide selected. Use 'sw <index>' to select a slide.\n";
            }
        }
        return;
    }

    std::cout << "Unknown command (executor): " << cmd.name << "\n";
}

