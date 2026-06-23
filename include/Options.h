#pragma once
#include <string>

/**
 * Opcije/Podesavanja programa
 */
class Options {
public:
    std::string input_image = "data/test.png";
    std::string output_folder = "out";
    int threshold;
    int hough_threshold;
    int hough_window;
    std::string operator_type = "sobel";
    static Options parse_options(int argc, char **argv);
};