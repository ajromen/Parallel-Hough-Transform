#pragma once
#include "Image.h"
#include <vector>
#include <atomic>

class HoughTransform {
public:
    struct DetectedLine {
        int rho;
        int theta;
        int votes;
    };

    int rho_max;
    int theta_steps;
    std::vector<std::atomic<int>> accumulator;

    HoughTransform();
    void compute(const Image& edges);
    void compute_parallel(const Image& edges);

    [[nodiscard]] std::vector<DetectedLine> detect_lines(int vote_threshold, int window = 5) const;
    [[nodiscard]] std::vector<DetectedLine> detect_lines_parallel(int vote_threshold, int window = 5) const;

    int acc_idx(int rho, int theta) const {
        return rho * theta_steps + theta;
    }

    [[nodiscard]] int rho_bins() const {
        return static_cast<int>(accumulator.size()) / theta_steps;
    }

private:
    void init(int width, int height);
    [[nodiscard]] bool is_local_max(int r, int t, int val, int window) const;
};
