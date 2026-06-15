#pragma once
#include <string>
#include <vector>
#include <sstream>

class MarkdownReport {
public:
    void addHeader(const std::string &text, int level);

    void addParagraph(const std::string &text);

    void addImage(const std::string &alt, const std::string &path);

    std::string returnImageLink(const std::string &alt, const std::string &path);

    void addTable(const std::vector<std::string> &headers,
                  const std::vector<std::vector<std::string> > &rows);

    void saveToFile(const std::string &path) const;

    void addTableOfContents(const std::vector<std::string> &sections);

private:
    std::ostringstream content;
};
