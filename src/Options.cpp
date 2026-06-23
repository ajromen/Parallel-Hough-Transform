#include <filesystem>
#include <iostream>
#include <Options.h>
#include <CLI/CLI.hpp>

/**
 * Ucitava, proverava i vraca cli flagove
 *
 * @return Popunjen Options objekat
 */
Options Options::parse_options(int argc, char **argv) {
    Options opt;

    CLI::App app{"Parallel Hough Transform"};

    opt.input_image = "data/test.png";
    opt.output_folder = "out";

    app.add_option("--input-image", opt.input_image, "Input image file");

    app.add_option("--output-folder", opt.output_folder, "Output result folder");
    app.add_option("--threshold", opt.threshold, "Prag za detekciju ivica (0-255)")->default_val(100);
    app.add_option("--hough-threshold", opt.hough_threshold, "Prag broja glasova za detekciju linija")->
            default_val(100);
    app.add_option("--hough-window", opt.hough_window, "Poluprecnik prozora za nemaksimalnu supresiju linija")->
            default_val(5);
    app.add_option("--operator-type", opt.operator_type, "Tip operatora za detekciju ivica (sobel/prewitt/canny)")->
            default_val("sobel");

    // salje exception ako je npr unet 'abc' za int
    try {
        app.parse(argc, argv);
    } catch (const CLI::ParseError &e) {
        std::exit(app.exit(e));
    }


    // postavlja apsolutne adrese
    opt.input_image = std::filesystem::absolute(opt.input_image).string();

    //kreiraj out folder
    std::filesystem::create_directories(opt.output_folder);
    opt.output_folder = std::filesystem::absolute(opt.output_folder).string();


    // proveravanje postojanja fajlova
    if (!std::filesystem::exists(opt.input_image)) {
        std::cout << opt.input_image;
        throw std::runtime_error("Image file not found: " + opt.input_image);
    }

    // if (!std::filesystem::is_empty(opt.output_folder)) {
    //     throw std::runtime_error("Output directory is not empty: " + opt.output_folder);
    // }

    if (opt.operator_type != "sobel" && opt.operator_type != "prewitt" && opt.operator_type != "canny") {
        throw std::runtime_error("Unsuported edge detection operator: " + opt.operator_type);
    }

    return opt;
}
