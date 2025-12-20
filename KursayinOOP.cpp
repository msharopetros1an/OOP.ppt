#include <iostream>
#include <string>
#include "tokenizer.hpp"
#include "parser.hpp"
#include "semantic.hpp"
#include "executor.hpp"
#include "presentation.hpp"
#include "Controller.hpp"

int main() {
    Presentation pres;
    std::string line;

    std::cout << "PPT-CLI (basic). Type commands or 'quit' to exit.\n";

    Controller controller;
    controller.run();
  
    return 0;
}
