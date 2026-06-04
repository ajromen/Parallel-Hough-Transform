#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "Image.h"
#include <stb_image.h>
#include <stb_image_write.h>
#include <stdexcept>

Image::Image() : width(0), height(0), isGrayscale(false) {
}

Image::Image(const std::string &file) : width(0), height(0), isGrayscale(false) {
    LoadFromFile(file);
}

Image::Image(const int width, const int height, bool isGrayscale) : width(width), height(height),
                                                                    isGrayscale(isGrayscale) {
    data.resize(width * height * (isGrayscale ? 1 : 3));
}

/**
 * Izracunava poziciju u 1D vektoru pomocu x i y koordinate
 *
 * @param y
 * @param x
 * @return poziciju u 1D vektoru piksela
 */
int Image::idx(int y, int x) const {
    if (isGrayscale)
        return y * width + x; // 1 bajt po pikselu
    return (y * width + x) * 3; // 3 bajta po pikselu
}

/**
 * Ucitava sliku iz zadatog fajla
 *
 * @param path ulazna putanja za ucitavanje slike
 */
void Image::LoadFromFile(const std::string &path) {
    int channels;
    uint8_t *raw = stbi_load(path.c_str(), &width, &height, &channels, 3);
    if (!raw)
        throw std::runtime_error("Failed to load image: " + path);

    // ako je broj kanala 1 znaci da je grayscale
    isGrayscale = (channels == 1);

    data.assign(raw, raw + width * height * 3);
    stbi_image_free(raw);
}


/**
 * Sacuvava sliku u zadati fajl
 *
 * @param path izlazna putanja za sacuvavanje
 */
void Image::SaveToFile(const std::string &path) const {
    int channels = isGrayscale ? 1 : 3;
    int result = stbi_write_png(path.c_str(), width, height, channels,
                                data.data(), width * channels);
    if (!result)
        throw std::runtime_error("Failed to save image: " + path);
}
