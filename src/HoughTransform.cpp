#include "HoughTransform.h"
#include <cmath>
#include <oneapi/tbb/parallel_for.h>
#include <oneapi/tbb/blocked_range.h>
#include <oneapi/tbb/concurrent_vector.h>

HoughTransform::HoughTransform() : rho_max(0), theta_steps(180) {}

/**
 *  Inicijalizuje akumulator i rho za transformaciju
 *
 * @param width sirina slike
 * @param height visina slike
 */
void HoughTransform::init(int width, int height) {
    rho_max = static_cast<int>(std::sqrt(width * width + height * height));
    int rho_bins = 2 * rho_max;

    accumulator = std::vector<std::atomic<int>>(rho_bins * theta_steps);
    for (int i = 0; i < rho_bins * theta_steps; i++) {
        accumulator[i].store(0);
    }
}

/**
 *  Izracunava Hough Transformaciju
 *
 * @param edges crno-bela slika sa detektovanim ivicama
 */
void HoughTransform::compute(const Image& edges) {
    init(edges.width, edges.height);

    for (int y = 0; y < edges.height; y++) {
        for (int x = 0; x < edges.width; x++) {
            if (edges.data[edges.idx(y, x)] == 0)
                continue;

            for (int t = 0; t < theta_steps; t++) {
                double theta = t * M_PI / 180.0;
                int rho = static_cast<int>(x * std::cos(theta) + y * std::sin(theta));
                accumulator[acc_idx(rho + rho_max, t)]++;
            }
        }
    }
}

/**
 *  Paralelno izracunava Hough Transformaciju
 *
 * @param edges crno-bela slika sa detektovanim ivicama
 */
void HoughTransform::compute_parallel(const Image& edges) {
    init(edges.width, edges.height);

    tbb::parallel_for(tbb::blocked_range<int>(0, edges.height), [&](const tbb::blocked_range<int>& r) {
        for (int y = r.begin(); y < r.end(); y++) {
            for (int x = 0; x < edges.width; x++) {
                if (edges.data[edges.idx(y, x)] == 0)
                    continue;

                for (int t = 0; t < theta_steps; t++) {
                    double theta = t * M_PI / 180.0;
                    int rho = static_cast<int>(x * std::cos(theta) + y * std::sin(theta));
                    accumulator[acc_idx(rho + rho_max, t)].fetch_add(1, std::memory_order_relaxed);
                }
            }
        }
    });
}


/**
 * Proverava da li je lokalni maksimum
 *
 * @param r
 * @param t
 * @param val
 * @param window
 * @return
 */
bool HoughTransform::is_local_max(int r, int t, int val, int window) const {
    int bins = rho_bins();

    for (int dr = -window; dr <= window; dr++) {
        for (int dt = -window; dt <= window; dt++) {
            if (dr == 0 && dt == 0)
                continue;

            int rr = r + dr;
            int tt = t + dt;
            if (rr < 0 || rr >= bins || tt < 0 || tt >= theta_steps)
                continue;

            if (accumulator[acc_idx(rr, tt)].load(std::memory_order_relaxed) > val)
                return false;
        }
    }

    return true;
}


std::vector<HoughTransform::DetectedLine> HoughTransform::detect_lines(int vote_threshold, int window) const {
    std::vector<DetectedLine> lines;
    int bins = rho_bins();

    for (int r = 0; r < bins; r++) {
        for (int t = 0; t < theta_steps; t++) {
            int val = accumulator[acc_idx(r, t)].load(std::memory_order_relaxed);
            if (val <= vote_threshold)
                continue;

            if (is_local_max(r, t, val, window))
                lines.push_back({r - rho_max, t, val});
        }
    }

    return lines;
}

std::vector<HoughTransform::DetectedLine> HoughTransform::detect_lines_parallel(int vote_threshold, int window) const {
    int bins = rho_bins();
    tbb::concurrent_vector<DetectedLine> found;

    tbb::parallel_for(tbb::blocked_range<int>(0, bins), [&](const tbb::blocked_range<int>& range) {
        for (int r = range.begin(); r < range.end(); r++) {
            for (int t = 0; t < theta_steps; t++) {
                int val = accumulator[acc_idx(r, t)].load(std::memory_order_relaxed);
                if (val <= vote_threshold)
                    continue;

                if (is_local_max(r, t, val, window))
                    found.push_back({r - rho_max, t, val});
            }
        }
    });

    return std::vector<DetectedLine>(found.begin(), found.end());
}