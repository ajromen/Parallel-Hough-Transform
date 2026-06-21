#include "LineDrawer.h"
#include <cmath>

namespace {

    /**
     * Postavlja jedan piksel na slici u zeljenu boju
     *
     * @param img slika za izmenu
     * @param x
     * @param y
     * @param r crvena
     * @param g zelena
     * @param b plava
     */
    void setPixel(Image &img, int x, int y, uint8_t r, uint8_t g, uint8_t b) {
        if (x < 0 || x >= img.width || y < 0 || y >= img.height)
            return;

        int pos = img.idx(y, x);
        if (img.isGrayscale) {
            img.data[pos] = r;
        } else {
            img.data[pos]     = r;
            img.data[pos + 1] = g;
            img.data[pos + 2] = b;
        }
    }
}


/**
 *  Na ulaznu sliku iscrtava zadate linije hogh transformacije
 *
 * @param src ulazna slika
 * @param lines detektovane linije iz hough transformacije
 * @param theta_steps korak
 * @return slika sa iscrtanim linijama
 */
Image LineDrawer::draw(const Image &src, const std::vector<HoughTransform::DetectedLine> &lines, int theta_steps) {
    Image result = src; // pravi kopiju ulazne slike

    constexpr uint8_t LINE_R = 255;
    constexpr uint8_t LINE_G = 0;
    constexpr uint8_t LINE_B = 0;

    for (const auto &line: lines) {
        double theta = line.theta * M_PI / theta_steps;
        double cos_t = std::cos(theta);
        double sin_t = std::sin(theta);

        if (std::abs(sin_t) > std::abs(cos_t)) {
            for (int x = 0; x < result.width; x++) {
                double y = (line.rho - x * cos_t) / sin_t;
                int yi = static_cast<int>(std::lround(y));
                setPixel(result, x, yi, LINE_R, LINE_G, LINE_B);
            }
        } else {
            for (int y = 0; y < result.height; y++) {
                double x = (line.rho - y * sin_t) / cos_t;
                int xi = static_cast<int>(std::lround(x));
                setPixel(result, xi, y, LINE_R, LINE_G, LINE_B);
            }
        }
    }

    return result;
}
