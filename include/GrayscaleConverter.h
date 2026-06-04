#pragma once
#include "Image.h"

class GrayscaleConverter {
public:
    static Image convert(const Image &src);

    static Image convert_parallel(const Image &src);
};


