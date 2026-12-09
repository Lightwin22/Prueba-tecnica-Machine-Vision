#pragma once

#include <opencv2/core.hpp>

// Resultados de la segmentacion
struct SegmentationResult
{
    cv::Mat mask;
    int regionCount = 0;
    double areaPercent = 0.0;
};

// Clase encargada de segmentar el material incandescente
class Segmenter
{
public:

    static SegmentationResult segmentHSV(
        const cv::Mat& hsvImage,
        int minComponentArea = 100
    );
};