#include "HoughTransform.h"
#include <cmath>
#include <oneapi/tbb/parallel_for.h>
#include <oneapi/tbb/blocked_range.h>

HoughTransform::HoughTransform() : rho_max(0), theta_steps(180) {}

void HoughTransform::init(int width, int height) {
    rho_max = static_cast<int>(std::sqrt(width * width + height * height));
    int rho_bins = 2 * rho_max;

    accumulator = std::vector<std::atomic<int>>(rho_bins * theta_steps);
    for (int i = 0; i < rho_bins * theta_steps; i++) {
        accumulator[i].store(0);
    }
}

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