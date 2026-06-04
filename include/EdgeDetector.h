#pragma once
#include "Image.h"

class EdgeDetector {
public:
    static Image detect(const Image &src, int threshold);

    static Image detect_parallel(const Image &src, int threshold);
};
