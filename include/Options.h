#pragma once
#include <string>
#include <vector>

/**
 * Opcije/Podesavanja programa
 */
struct Options {
    std::string output_folder;
    std::vector<std::string> input_images;
    std::vector<std::string> input_images_abs;
    int threshold;
    int hough_threshold;
    int hough_window;

    static Options parse_options(int argc, char **argv);
};
