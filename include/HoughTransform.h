#pragma once
#include "Image.h"
#include <vector>
#include <atomic>

class HoughTransform {
public:
    int rho_max;
    int theta_steps;
    std::vector<std::atomic<int>> accumulator;

    HoughTransform();
    void compute(const Image& edges);
    void compute_parallel(const Image& edges);

    int acc_idx(int rho, int theta) const {
        return rho * theta_steps + theta;
    }

private:
    void init(int width, int height);
};
