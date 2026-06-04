#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct Image {
    int width, height;
    std::vector<uint8_t> data;
    bool isGrayscale = false;

    Image();

    Image(const std::string &file);

    Image(int width, int height, bool isGrayscale);

    [[nodiscard]] int idx(int y, int x) const;

    void SaveToFile(const std::string &path) const;

    void LoadFromFile(const std::string &path);
};
