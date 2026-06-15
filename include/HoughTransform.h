#pragma once
#include "Image.h"
#include <vector>
#include <atomic>

class HoughTransform {
    void init(int width, int height);

    bool is_local_max(int r, int t, int val, int window) const;

public:
    struct DetectedLine {
        int rho;
        int theta;
        int votes;
    };

    int rho_max;
    int theta_steps;
    std::vector<std::atomic<int> > accumulator;

    HoughTransform();

    void compute(const Image &edges);

    void compute_parallel(const Image &edges);

    std::vector<DetectedLine> detect_lines(int vote_threshold, int window = 5) const;

    std::vector<DetectedLine> detect_lines_parallel(int vote_threshold, int window = 5) const;

    int acc_idx(int rho, int theta) const {
        return rho * theta_steps + theta;
    }

    int rho_bins() const {
        return static_cast<int>(accumulator.size()) / theta_steps;
    }

    const std::vector<std::atomic<int> > &getAccumulator() const {
        return accumulator;
    }

    int getRhoBins() const {
        return rho_bins();
    }
};
