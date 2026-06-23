#include "EdgeDetector.h"
#include <cmath>
#include <oneapi/tbb/parallel_for.h>

/**
 * Detektuje ivice u slici koristeci Sobel operator
 *
 * @param src Ulazna grayscale slika
 * @param threshold
 * @param operationType sobel prewitt canny
 * @return Binarna slika ivica 0 ili 255
 */
Image EdgeDetector::detect(const Image &src, int threshold, const std::string &operationType) {
    if (operationType == "sobel") {
        return apply_sobel(src, threshold);
    }
    if (operationType == "prewitt") {
        return apply_prewitt(src, threshold);
    }
    return apply_canny(src, threshold);
}

Image EdgeDetector::apply_sobel(const Image &src, int threshold) {
    auto width = src.width;
    auto height = src.height;
    Image result(width, height, true);

    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            int gx = -src.data[src.idx(i - 1, j - 1)] + src.data[src.idx(i - 1, j + 1)]
                     - 2 * src.data[src.idx(i, j - 1)] + 2 * src.data[src.idx(i, j + 1)]
                     - src.data[src.idx(i + 1, j - 1)] + src.data[src.idx(i + 1, j + 1)];

            int gy = -src.data[src.idx(i - 1, j - 1)] - 2 * src.data[src.idx(i - 1, j)] - src.data[src.
                         idx(i - 1, j + 1)]
                     + src.data[src.idx(i + 1, j - 1)] + 2 * src.data[src.idx(i + 1, j)] + src.data[src.idx(
                         i + 1, j + 1)];

            int g = static_cast<int>(std::sqrt(gx * gx + gy * gy));
            result.data[result.idx(i, j)] = g > threshold ? 255 : 0;
        }
    }

    return result;
}

Image EdgeDetector::apply_prewitt(const Image &src, int threshold) {
    auto width = src.width;
    auto height = src.height;
    Image result(width, height, true);

    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            int gx = -src.data[src.idx(i - 1, j - 1)] + src.data[src.idx(i - 1, j + 1)]
                     - src.data[src.idx(i, j - 1)] + src.data[src.idx(i, j + 1)]
                     - src.data[src.idx(i + 1, j - 1)] + src.data[src.idx(i + 1, j + 1)];

            int gy = -src.data[src.idx(i - 1, j - 1)] - src.data[src.idx(i - 1, j)] - src.data[src.idx(i - 1, j + 1)]
                     + src.data[src.idx(i + 1, j - 1)] + src.data[src.idx(i + 1, j)] + src.data[src.idx(i + 1, j + 1)];

            int g = static_cast<int>(std::sqrt(gx * gx + gy * gy));
            result.data[result.idx(i, j)] = g > threshold ? 255 : 0;
        }
    }

    return result;
}

/**
 * Paralelno detektuje ivice u slici koristeci Sobel operator
 *
 * @param src Ulazna grayscale slika
 * @param threshold
 * @return Binarna slika ivica 0 ili 255
 */
Image EdgeDetector::detect_parallel(const Image &src, int threshold, const std::string &operationType) {
    if (operationType == "sobel") {
        return apply_sobel_parallel(src, threshold);
    }
    if (operationType == "prewitt") {
        return apply_prewitt_parallel(src, threshold);
    }
    return apply_canny(src, threshold);
}

Image EdgeDetector::apply_sobel_parallel(const Image &src, int threshold) {
    auto width = src.width;
    auto height = src.height;
    Image result(width, height, true);

    tbb::parallel_for(tbb::blocked_range<int>(1, height - 1), [&](const tbb::blocked_range<int> &r) {
        for (int i = r.begin(); i < r.end(); i++) {
            for (int j = 1; j < width - 1; j++) {
                int gx = -src.data[src.idx(i - 1, j - 1)] + src.data[src.idx(i - 1, j + 1)]
                         - 2 * src.data[src.idx(i, j - 1)] + 2 * src.data[src.idx(i, j + 1)]
                         - src.data[src.idx(i + 1, j - 1)] + src.data[src.idx(i + 1, j + 1)];

                int gy = -src.data[src.idx(i - 1, j - 1)] - 2 * src.data[src.idx(i - 1, j)] - src.data[src.idx(
                             i - 1, j + 1)]
                         + src.data[src.idx(i + 1, j - 1)] + 2 * src.data[src.idx(i + 1, j)] + src.data[src.idx(
                             i + 1, j + 1)];

                int g = static_cast<int>(std::sqrt(gx * gx + gy * gy));
                result.data[result.idx(i, j)] = g > threshold ? 255 : 0;
            }
        }
    });

    return result;
}

Image EdgeDetector::apply_prewitt_parallel(const Image &src, int threshold) {
    auto width = src.width;
    auto height = src.height;
    Image result(width, height, true);

    tbb::parallel_for(tbb::blocked_range<int>(1, height - 1), [&](const tbb::blocked_range<int> &r) {
        for (int i = r.begin(); i < r.end(); i++) {
            for (int j = 1; j < width - 1; j++) {
                int gx = -src.data[src.idx(i - 1, j - 1)] + src.data[src.idx(i - 1, j + 1)]
                         - src.data[src.idx(i, j - 1)] + src.data[src.idx(i, j + 1)]
                         - src.data[src.idx(i + 1, j - 1)] + src.data[src.idx(i + 1, j + 1)];

                int gy = -src.data[src.idx(i - 1, j - 1)] - src.data[src.idx(i - 1, j)] - src.data[src.
                             idx(i - 1, j + 1)]
                         + src.data[src.idx(i + 1, j - 1)] + src.data[src.idx(i + 1, j)] + src.data[src.idx(
                             i + 1, j + 1)];

                int g = static_cast<int>(std::sqrt(gx * gx + gy * gy));
                result.data[result.idx(i, j)] = g > threshold ? 255 : 0;
            }
        }
    });

    return result;
}

Image EdgeDetector::gaussian_blur(const Image &src) {
    static constexpr int K[5][5] = {
        {1, 4, 6, 4, 1},
        {4, 16, 24, 16, 4},
        {6, 24, 36, 24, 6},
        {4, 16, 24, 16, 4},
        {1, 4, 6, 4, 1}
    };
    static constexpr int KSUM = 256;

    Image result(src.width, src.height, true);
    for (int i = 2; i < src.height - 2; i++) {
        for (int j = 2; j < src.width - 2; j++) {
            int acc = 0;
            for (int di = -2; di <= 2; di++)
                for (int dj = -2; dj <= 2; dj++)
                    acc += K[di + 2][dj + 2] * src.data[src.idx(i + di, j + dj)];
            result.data[result.idx(i, j)] = acc / KSUM;
        }
    }
    return result;
}

Image EdgeDetector::gaussian_blur_parallel(const Image &src) {
    static constexpr int K[5][5] = {
        {1, 4, 6, 4, 1},
        {4, 16, 24, 16, 4},
        {6, 24, 36, 24, 6},
        {4, 16, 24, 16, 4},
        {1, 4, 6, 4, 1}
    };
    static constexpr int KSUM = 256;

    Image result(src.width, src.height, true);

    tbb::parallel_for(tbb::blocked_range<int>(2, src.height - 2), [&](const tbb::blocked_range<int> &r) {
        for (int i = r.begin(); i < r.end(); i++) {
            for (int j = 2; j < src.width - 2; j++) {
                int acc = 0;
                for (int di = -2; di <= 2; di++)
                    for (int dj = -2; dj <= 2; dj++)
                        acc += K[di + 2][dj + 2] * src.data[src.idx(i + di, j + dj)];
                result.data[result.idx(i, j)] = acc / KSUM;
            }
        }
    });

    return result;
}

Image EdgeDetector::hysteresis(const Image &nms, int low, int high) {
    auto width = nms.width;
    auto height = nms.height;
    Image result(width, height, true);

    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            int v = nms.data[nms.idx(i, j)];
            if (v >= high) {
                result.data[result.idx(i, j)] = 255;
            } else if (v >= low) {
                bool connected = false;
                for (int di = -1; di <= 1 && !connected; di++)
                    for (int dj = -1; dj <= 1 && !connected; dj++)
                        if (nms.data[nms.idx(i + di, j + dj)] >= high)
                            connected = true;
                result.data[result.idx(i, j)] = connected ? 255 : 0;
            }
        }
    }
    return result;
}

Image EdgeDetector::apply_canny(const Image &src, int threshold) {
    int low = threshold;
    int high = threshold * 2;

    Image blurred = gaussian_blur(src);

    auto width = src.width;
    auto height = src.height;
    Image magnitude(width, height, true);
    Image angle_img(width, height, true);

    for (int i = 2; i < height - 2; i++) {
        for (int j = 2; j < width - 2; j++) {
            int gx = -blurred.data[blurred.idx(i - 1, j - 1)] + blurred.data[blurred.idx(i - 1, j + 1)]
                     - 2 * blurred.data[blurred.idx(i, j - 1)] + 2 * blurred.data[blurred.idx(i, j + 1)]
                     - blurred.data[blurred.idx(i + 1, j - 1)] + blurred.data[blurred.idx(i + 1, j + 1)];

            int gy = -blurred.data[blurred.idx(i - 1, j - 1)] - 2 * blurred.data[blurred.idx(i - 1, j)] - blurred.data[
                         blurred.idx(i - 1, j + 1)]
                     + blurred.data[blurred.idx(i + 1, j - 1)] + 2 * blurred.data[blurred.idx(i + 1, j)] + blurred.data[
                         blurred.idx(i + 1, j + 1)];

            magnitude.data[magnitude.idx(i, j)] = static_cast<int>(std::sqrt(gx * gx + gy * gy));
            float deg = 0.0f;
            if (gx != 0 || gy != 0)
                deg = std::atan2((float) gy, (float) gx) * 180.0f / M_PI;
            if (deg < 0) deg += 180.0f;
            angle_img.data[angle_img.idx(i, j)] = static_cast<int>(deg);
        }
    }

    Image nms = non_max_suppression(magnitude, angle_img);
    return hysteresis(nms, low, high);
}

Image EdgeDetector::non_max_suppression(const Image &magnitude, const Image &angle_img) {
    auto width = magnitude.width;
    auto height = magnitude.height;
    Image nms(width, height, true);

    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            int mag = magnitude.data[magnitude.idx(i, j)];
            float deg = angle_img.data[angle_img.idx(i, j)];

            int p1, p2;
            if (deg < 22.5f || deg >= 157.5f) {
                p1 = magnitude.data[magnitude.idx(i, j - 1)];
                p2 = magnitude.data[magnitude.idx(i, j + 1)];
            } else if (deg < 67.5f) {
                p1 = magnitude.data[magnitude.idx(i - 1, j + 1)];
                p2 = magnitude.data[magnitude.idx(i + 1, j - 1)];
            } else if (deg < 112.5f) {
                p1 = magnitude.data[magnitude.idx(i - 1, j)];
                p2 = magnitude.data[magnitude.idx(i + 1, j)];
            } else {
                p1 = magnitude.data[magnitude.idx(i - 1, j - 1)];
                p2 = magnitude.data[magnitude.idx(i + 1, j + 1)];
            }

            nms.data[nms.idx(i, j)] = (mag >= p1 && mag >= p2) ? mag : 0;
        }
    }
    return nms;
}

Image EdgeDetector::apply_canny_parallel(const Image &src, int threshold) {
    int low = threshold;
    int high = threshold * 2;

    Image blurred = gaussian_blur_parallel(src);

    auto width = src.width;
    auto height = src.height;
    Image magnitude(width, height, true);
    Image angle_img(width, height, true);

    tbb::parallel_for(tbb::blocked_range<int>(1, height - 1), [&](const tbb::blocked_range<int> &r) {
        for (int i = 2; i < height - 2; i++) {
            for (int j = 2; j < width - 2; j++) {
                int gx = -blurred.data[blurred.idx(i - 1, j - 1)] + blurred.data[blurred.idx(i - 1, j + 1)]
                         - 2 * blurred.data[blurred.idx(i, j - 1)] + 2 * blurred.data[blurred.idx(i, j + 1)]
                         - blurred.data[blurred.idx(i + 1, j - 1)] + blurred.data[blurred.idx(i + 1, j + 1)];

                int gy = -blurred.data[blurred.idx(i - 1, j - 1)] - 2 * blurred.data[blurred.idx(i - 1, j)] - blurred.
                         data[blurred.idx(i - 1, j + 1)]
                         + blurred.data[blurred.idx(i + 1, j - 1)] + 2 * blurred.data[blurred.idx(i + 1, j)] + blurred.
                         data[blurred.idx(i + 1, j + 1)];

                magnitude.data[magnitude.idx(i, j)] = static_cast<int>(std::sqrt(gx * gx + gy * gy));
                float deg = 0.0f;
                if (gx != 0 || gy != 0)
                    deg = std::atan2((float) gy, (float) gx) * 180.0f / M_PI;
                if (deg < 0) deg += 180.0f;
                angle_img.data[angle_img.idx(i, j)] = static_cast<int>(deg);
            }
        }
    });

    Image nms = non_max_suppression(magnitude, angle_img);
    return hysteresis(nms, low, high);
}
