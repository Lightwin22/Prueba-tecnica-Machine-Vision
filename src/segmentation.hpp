#pragma once
#include <opencv2/core.hpp>

struct Parameters {
    int hue_max = 25;       // OpenCV: H in [0,179]; red crosses zero.
    int hue_wrap = 170;
    int saturation_min = 90;
    int value_min = 35;
    int red_excess = 15;    // R must exceed both G and B by this amount.
    double min_area_ratio = 0.000015;
    double min_height_ratio = 0.025;
    double min_aspect = 1.5; // Height / width of a candidate component.
    double morphology_ratio = 0.002;
};

struct Segmentation {
    cv::Mat mask;
    int regions = 0;
    int area = 0;
};
Segmentation segment(const cv::Mat& bgr, const Parameters& parameters);
