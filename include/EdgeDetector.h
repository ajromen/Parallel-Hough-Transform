#pragma once
#include "Image.h"

class EdgeDetector {
public:
    static Image detect(const Image &src, int threshold);

    static Image detect(const Image &src, int threshold, const std::string &operationType);

    static Image detect_parallel(const Image &src, int threshold, const std::string &operationType);

private:
    static Image apply_sobel(const Image &src, int threshold);

    static Image apply_sobel_parallel(const Image &src, int threshold);

    static Image apply_prewitt(const Image &src, int threshold);

    static Image apply_prewitt_parallel(const Image &src, int threshold);

    static Image apply_canny(const Image &src, int threshold);

    static Image apply_canny_parallel(const Image &src, int threshold);

    static Image gaussian_blur(const Image &src);

    static Image gaussian_blur_parallel(const Image &src);

    static Image non_max_suppression(const Image &magnitude, const Image &angle_img);

    static Image hysteresis(const Image &nms, int low, int high);
};
