#include <iostream>

#include "Options.h"

int main(int argc, char **argv) {
    Options opt = Options::parse_options(argc, argv);

    std::cout << "Hello, World!" << std::endl;
    return 0;
}
