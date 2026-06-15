#pragma once

#include "HoughTransform.h"
#include "Image.h"

class HoughVisualizer {
public:

    static Image createAccumulatorImage(
        const HoughTransform& hough
    );
};