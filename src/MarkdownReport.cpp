#include "MarkdownReport.h"
#include <algorithm>
#include <fstream>
#include <stdexcept>

void MarkdownReport::addHeader(const std::string &text, int level) {
    std::string prefix(std::clamp(level, 1, 6), '#');
    content << prefix << " " << text << "\n\n";
}

void MarkdownReport::addParagraph(const std::string &text) {
    content << text << "\n\n";
}

void MarkdownReport::addImage(const std::string &alt, const std::string &path) {
    content << "![" << alt << "](" << path << ")\n\n";
}

std::string MarkdownReport::returnImageLink(const std::string &alt, const std::string &path) {
    return "![" + alt + "](" + path + ")";
}


void MarkdownReport::addTable(const std::vector<std::string> &headers,
                              const std::vector<std::vector<std::string> > &rows) {
    content << "| ";
    for (const auto &h: headers)
        content << h << " | ";
    content << "\n";

    content << "| ";
    for (size_t i = 0; i < headers.size(); i++)
        content << "--- | ";
    content << "\n";

    for (const auto &row: rows) {
        content << "| ";
        for (const auto &cell: row)
            content << cell << " | ";
        content << "\n";
    }
    content << "\n";
}

void MarkdownReport::saveToFile(const std::string &path) const {
    std::ofstream f(path);
    if (!f)
        throw std::runtime_error("Cannot write report: " + path);
    f << content.str();
}

void MarkdownReport::addTableOfContents(const std::vector<std::string> &sections) {
    content << "## Sadržaj\n\n";
    for (size_t i = 0; i < sections.size(); i++) {
        // markdown link — mala slova, razmaci postaju -
        std::string link = sections[i];
        std::transform(link.begin(), link.end(), link.begin(), ::tolower);
        std::replace(link.begin(), link.end(), ' ', '-');
        content << (i + 1) << ". [" << sections[i] << "](#" << link << ")\n";
    }
    content << "\n";
}
