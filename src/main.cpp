#include <iostream>
#include <fstream>
#include <chrono>
#include <string>
#include "Options.h"
#include "Image.h"
#include "GrayscaleConverter.h"
#include "MarkdownReport.h"

using ms = std::chrono::duration<double, std::milli>;

static double measure(auto &&fn) {
    auto t0 = std::chrono::high_resolution_clock::now();
    fn();
    auto t1 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<ms>(t1 - t0).count();
}

int main(int argc, char **argv) {
    Options opt = Options::parse_options(argc, argv);

    //  Ucitavanje
    Image src;
    double t_load = measure([&] { src.LoadFromFile(opt.input_image); });
    src.SaveToFile(opt.output_folder + "/src.png");

    //  Grayscale
    Image gray_serial, gray_parallel;

    double t_gray_serial = measure([&] { gray_serial = GrayscaleConverter::convert(src); });
    double t_gray_parallel = measure([&] { gray_parallel = GrayscaleConverter::convert_parallel(src); });

    gray_serial.SaveToFile(opt.output_folder + "/grayscale_serial.png");
    gray_parallel.SaveToFile(opt.output_folder + "/grayscale_parallel.png");


    // Markdown
    MarkdownReport report;
    report.addHeader("Parallel Hough Transform", 1);
    report.addTableOfContents({
        "Grayscale konverzija",
        "Detekcija ivica",
        "Hough transformacija",
        "Detekcija linija"
    });
    report.addHeader("Grayscale konverzija", 2);
    report.addHeader("Slike", 3);
    report.addImage("Originalna slika", "src.png");
    report.addImage("Grayscale", "grayscale_parallel.png");
    report.addHeader("Vremena", 3);
    report.addTable(
        {"Serijski (ms)", "Paralelno (ms)", "Ubrzanje"},
        {
            {
                std::to_string(t_gray_serial), std::to_string(t_gray_parallel),
                std::to_string(t_gray_serial / t_gray_parallel) + "x"
            },
        }
    );
    report.saveToFile(opt.output_folder + "/report.md");
    std::cout << "Gotovo. Rezultati: " << opt.output_folder << "/report.md\n";
    return 0;
}
