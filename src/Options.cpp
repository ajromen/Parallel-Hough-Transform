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

    opt.output_folder = "out";


    app.add_option("--output-folder", opt.output_folder, "Output result folder");
    app.add_option("--threshold", opt.threshold, "Prag za detekciju ivica (0-255)")->default_val(100);
    app.add_option("--hough-threshold", opt.hough_threshold, "Prag broja glasova za detekciju linija")->default_val(100);
    app.add_option("--hough-window", opt.hough_window, "Poluprecnik prozora za nemaksimalnu supresiju linija")->default_val(5);
    app.add_option("--input-image", opt.input_images, "Input image file(s)")->required();

    // salje exception ako je npr unet 'abc' za int
    try {
        app.parse(argc, argv);
    } catch (const CLI::ParseError &e) {
        std::exit(app.exit(e));
    }

    //kreiraj out folder
    std::filesystem::create_directories(opt.output_folder);
    opt.output_folder = std::filesystem::absolute(opt.output_folder).string();


    // proveravanje postojanja fajlova
    for (const auto& img : opt.input_images) {
        std::string abs_img = std::filesystem::absolute(img).string();
        if (!std::filesystem::exists(abs_img))
            throw std::runtime_error("Image file not found: " + abs_img);
        opt.input_images_abs.push_back(abs_img);  // ili direktno modifikuj input_images
    }
    //
    // if (!std::filesystem::is_empty(opt.output_folder)) {
    //     throw std::runtime_error("Output directory is not empty: " + opt.output_folder);
    // }

    return opt;
}
