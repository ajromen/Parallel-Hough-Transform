#include "EdgeDetector.h"
#include <cmath>
#include <oneapi/tbb/parallel_for.h>

/**
 * Detektuje ivice u slici koristeci Sobel operator
 *
 * @param src Ulazna grayscale slika
 * @param threshold
 * @return Binarna slika ivica 0 ili 255
 */
Image EdgeDetector::detect(const Image &src, int threshold) {
    auto width = src.width;
    auto height = src.height;
    Image result(width, height, true);

    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            int gx = -src.data[src.idx(i-1, j-1)] + src.data[src.idx(i-1, j+1)]
                   - 2*src.data[src.idx(i,   j-1)] + 2*src.data[src.idx(i,   j+1)]
                   - src.data[src.idx(i+1, j-1)] + src.data[src.idx(i+1, j+1)];

            int gy = -src.data[src.idx(i-1, j-1)] - 2*src.data[src.idx(i-1, j)]  - src.data[src.idx(i-1, j+1)]
                   +  src.data[src.idx(i+1, j-1)] + 2*src.data[src.idx(i+1, j)]  + src.data[src.idx(i+1, j+1)];

            int g = static_cast<int>(std::sqrt(gx*gx + gy*gy));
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
Image EdgeDetector::detect_parallel(const Image &src, int threshold) {
    auto width = src.width;
    auto height = src.height;
    Image result(width, height, true);

    tbb::parallel_for(tbb::blocked_range<int>(1, height - 1), [&](const tbb::blocked_range<int>& r) {
        for (int i = r.begin(); i < r.end(); i++) {
            for (int j = 1; j < width - 1; j++) {
                int gx = -src.data[src.idx(i-1, j-1)] + src.data[src.idx(i-1, j+1)]
                       - 2*src.data[src.idx(i,   j-1)] + 2*src.data[src.idx(i,   j+1)]
                       - src.data[src.idx(i+1, j-1)] + src.data[src.idx(i+1, j+1)];

                int gy = -src.data[src.idx(i-1, j-1)] - 2*src.data[src.idx(i-1, j)]  - src.data[src.idx(i-1, j+1)]
                       +  src.data[src.idx(i+1, j-1)] + 2*src.data[src.idx(i+1, j)]  + src.data[src.idx(i+1, j+1)];

                int g = static_cast<int>(std::sqrt(gx*gx + gy*gy));
                result.data[result.idx(i, j)] = g > threshold ? 255 : 0;
            }
        }
    });

    return result;

}

