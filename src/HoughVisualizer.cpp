#include "HoughVisualizer.h"
#include <algorithm>
#include <cmath>


/**
 *  Kreira sliku akumulatorskog prostora
 *
 * @param hough transformacija za kreiranje slike
 * @return sliku vizualizacije
 */
Image HoughVisualizer::createAccumulatorImage(const HoughTransform &hough) {
    int width = hough.theta_steps;
    int height = hough.rho_bins();

    Image result(width, height, true);

    int max_vote = 1;
    for (int r = 0; r < height; r++) {
        for (int t = 0; t < width; t++) {
            int value = hough.accumulator[hough.acc_idx(r, t)].load();
            max_vote = std::max(max_vote, value);
        }
    }

    for (int r = 0; r < height; r++) {
        for (int t = 0; t < width; t++) {
            int value = hough.accumulator[hough.acc_idx(r, t)].load();
            uint8_t pixel = static_cast<uint8_t>(255.0 * value / max_vote);
            result.data[result.idx(r, t)] = pixel;
        }
    }

    return result;
}
