#pragma once
#include "Image.h"
#include "HoughTransform.h"
#include <vector>

class LineDrawer {
public:
    static Image draw(const Image &src, const std::vector<HoughTransform::DetectedLine> &lines, int theta_steps);
};
