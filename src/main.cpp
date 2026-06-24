#include <iostream>
#include <fstream>
#include <chrono>
#include <filesystem>
#include <string>
#include <thread>
#include <oneapi/tbb/blocked_range.h>
#include <oneapi/tbb/info.h>
#include <oneapi/tbb/parallel_for.h>

#include "EdgeDetector.h"
#include "Options.h"
#include "Image.h"
#include "GrayscaleConverter.h"
#include "HoughTransform.h"
#include "LineDrawer.h"
#include "MarkdownReport.h"
#include "HoughVisualizer.h"

using ms = std::chrono::duration<double, std::milli>;

static double measure(auto &&fn) {
    auto t0 = std::chrono::high_resolution_clock::now();
    fn();
    auto t1 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<ms>(t1 - t0).count();
}

int main(int argc, char **argv) {
    Options opt = Options::parse_options(argc, argv);

    tbb::parallel_for(
        tbb::blocked_range<size_t>(0, opt.input_images_abs.size()),
        [&](const tbb::blocked_range<size_t> &r) {
            for (size_t i = r.begin(); i != r.end(); ++i) {
                const auto &input_image = opt.input_images_abs[i];
                std::string image_name = std::filesystem::path(input_image).stem().string();
                std::string out = opt.output_folder + "/" + image_name;
                std::filesystem::create_directories(out);

                //  Ucitavanje
                Image src;
                double t_load = measure([&] { src.LoadFromFile(input_image); });
                src.SaveToFile(out + "/src.png");

                //  Grayscale
                Image gray_serial, gray_parallel;
                double t_gray_serial = measure([&] { gray_serial = GrayscaleConverter::convert(src); });
                double t_gray_parallel = measure([&] { gray_parallel = GrayscaleConverter::convert_parallel(src); });
                gray_serial.SaveToFile(out + "/grayscale_serial.png");
                gray_parallel.SaveToFile(out + "/grayscale_parallel.png");

                //  Detekcija ivica
                Image edges_serial, edges_parallel;
                double t_edges_serial = measure([&] {
                    edges_serial = EdgeDetector::detect(gray_parallel, opt.threshold);
                });
                double t_edges_parallel = measure([&] {
                    edges_parallel = EdgeDetector::detect_parallel(gray_parallel, opt.threshold);
                });
                edges_serial.SaveToFile(out + "/edges_serial.png");
                edges_parallel.SaveToFile(out + "/edges_parallel.png");

                // Hough transformacija
                HoughTransform ht_serial, ht_parallel;
                double t_hough_serial = measure([&] { ht_serial.compute(edges_parallel); });
                double t_hough_parallel = measure([&] { ht_parallel.compute_parallel(edges_parallel); });

                // Vizuelizacija histograma prostora
                Image accumulator = HoughVisualizer::createAccumulatorImage(ht_parallel);
                accumulator.SaveToFile(out + "/hough_space.png");

                // Detekcija linija (lokalni maksimumi u akumulatoru)
                std::vector<HoughTransform::DetectedLine> lines_serial, lines_parallel;
                double t_lines_serial = measure([&] {
                    lines_serial = ht_serial.detect_lines(opt.hough_threshold, opt.hough_window);
                });
                double t_lines_parallel = measure([&] {
                    lines_parallel = ht_parallel.detect_lines_parallel(opt.hough_threshold, opt.hough_window);
                });

                Image lines_image = LineDrawer::draw(src, lines_parallel, ht_parallel.theta_steps);
                lines_image.SaveToFile(out + "/lines.png");

                //  Markdown izvestaj
                MarkdownReport report;
                report.addHeader("Parallel Hough Transform", 1);
                report.addTableOfContents({
                    "Parametri i informacije",
                    "Grayscale konverzija",
                    "Detekcija ivica",
                    "Hough transformacija",
                    "Parametarski prostor",
                    "Detekcija linija",
                    "Rezultati"
                });

                report.addHeader("Parametri i informacije", 2);

                report.addTable(
                    {"Parametar", "Vrednost"},
                    {
                        {"Ulazna slika", input_image},
                        {"Izlazni folder", out},
                        {"Prag za ivice", std::to_string(opt.threshold)},
                        {"Hough prag", std::to_string(opt.hough_threshold)},
                        {"Hough prozor", std::to_string(opt.hough_window)},
                        {"TBB niti", std::to_string(tbb::info::default_concurrency())},
                        {"Hardverske niti", std::to_string(std::thread::hardware_concurrency())}
                    }
                );

                report.addHeader("Grayscale konverzija", 2);
                report.addHeader("Slike", 3);

                report.addTable({"Originalna slika", "Crno-bela slika"},
                                {
                                    {
                                        report.returnImageLink("Originalna slika", "src.png"),
                                        report.returnImageLink("Grayscale", "grayscale_parallel.png")
                                    }
                                });
                report.addHeader("Vremena", 3);
                report.addTable(
                    {"Serijski (ms)", "Paralelno (ms)", "Ubrzanje"},
                    {
                        {
                            std::to_string(t_gray_serial), std::to_string(t_gray_parallel),
                            std::to_string(t_gray_serial / t_gray_parallel) + "x"
                        }
                    }
                );

                report.addHeader("Detekcija ivica", 2);
                report.addHeader("Slike", 3);
                report.addImage("Ivice", "edges_serial.png");
                report.addHeader("Vremena", 3);
                report.addTable(
                    {"Serijski (ms)", "Paralelno (ms)", "Ubrzanje"},
                    {
                        {
                            std::to_string(t_edges_serial), std::to_string(t_edges_parallel),
                            std::to_string(t_edges_serial / t_edges_parallel) + "x"
                        }
                    }
                );

                report.addHeader("Hough transformacija", 2);
                report.addHeader("Vremena", 3);
                report.addTable(
                    {"Serijski (ms)", "Paralelno (ms)", "Ubrzanje"},
                    {
                        {
                            std::to_string(t_hough_serial), std::to_string(t_hough_parallel),
                            std::to_string(t_hough_serial / t_hough_parallel) + "x"
                        }
                    }
                );

                report.addHeader("Parametarski prostor", 3);
                report.addImage("Hough accumulator histogram", "hough_space.png");

                report.addHeader("Detekcija linija", 2);
                report.addHeader("Broj detektovanih linija", 3);
                report.addTable(
                    {"Serijski", "Paralelno"},
                    {{std::to_string(lines_serial.size()), std::to_string(lines_parallel.size())}}
                );
                report.addHeader("Vremena", 3);
                report.addTable(
                    {"Serijski (ms)", "Paralelno (ms)", "Ubrzanje"},
                    {
                        {
                            std::to_string(t_lines_serial), std::to_string(t_lines_parallel),
                            std::to_string(t_lines_serial / t_lines_parallel) + "x"
                        }
                    }
                );
                report.addHeader("Vizualizacija", 3);
                report.addImage("Detektovane linije", "lines.png");

                report.addHeader("Rezultati", 2);
                report.addTable(
                    {"Faza", "Serijski (ms)", "Paralelno (ms)", "Ubrzanje"},
                    {
                        {"Ucitavanje", std::to_string(t_load), "-", "-"},
                        {
                            "Grayscale", std::to_string(t_gray_serial), std::to_string(t_gray_parallel),
                            std::to_string(t_gray_serial / t_gray_parallel) + "x"
                        },
                        {
                            "Detekcija ivica", std::to_string(t_edges_serial), std::to_string(t_edges_parallel),
                            std::to_string(t_edges_serial / t_edges_parallel) + "x"
                        },
                        {
                            "Hough transformacija", std::to_string(t_hough_serial), std::to_string(t_hough_parallel),
                            std::to_string(t_hough_serial / t_hough_parallel) + "x"
                        },
                        {
                            "Detekcija linija", std::to_string(t_lines_serial), std::to_string(t_lines_parallel),
                            std::to_string(t_lines_serial / t_lines_parallel) + "x"
                        },
                    }
                );

                report.saveToFile(out + "/report.md");
                std::cout << "Gotovo. Rezultati: " << out << "/report.md\n";
            }
        });

    return 0;
}
