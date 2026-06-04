#include "GrayscaleConverter.h"

#include <oneapi/tbb/parallel_for.h>
struct Image;

/**
 * Konvertuje sliku u grayscale
 *
 * @param src Ulazna slika
 * @return Izlazna slika konvertovana u grayscale
 */
Image GrayscaleConverter::convert(const Image &src) {
    if (src.isGrayscale)
        return src; // vraca kopiju

    auto width = src.width;
    auto height = src.height;

    Image result(width, height, true);

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int pos = src.idx(i, j);
            uint8_t gray = 0.299f * src.data[pos]
                         + 0.587f * src.data[pos + 1]
                         + 0.114f * src.data[pos + 2];
            result.data[result.idx(i, j)] = gray;

        }
    }

    return result;
}

/**
 * Paralelno konvertuje sliku u grayscale
 *
 * @param src Ulazna slika
 * @return Izlazna slika konvertovana u grayscale
 */
Image GrayscaleConverter::convert_parallel(const Image &src) {
    if (src.isGrayscale)
        return src; // vraca kopiju

    auto width = src.width;
    auto height = src.height;

    Image result(width, height, true);

    tbb::parallel_for(tbb::blocked_range<int>(0, src.height), [&](const tbb::blocked_range<int>& r) {
        for (int i = r.begin(); i < r.end(); i++) {
            for (int j = 0; j < width; j++) {
                int pos = src.idx(i, j);
                uint8_t gray = 0.299f * src.data[pos]
                             + 0.587f * src.data[pos + 1]
                             + 0.114f * src.data[pos + 2];
                result.data[result.idx(i, j)] = gray;
            }
        }
    });

    return result;
}
