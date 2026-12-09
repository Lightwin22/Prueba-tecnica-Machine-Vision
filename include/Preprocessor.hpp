
#pragma once

#include <opencv2/core.hpp>

class Preprocessor
{
public:

    // Normaliza la imagen a formato BGR de 8 bits
    static cv::Mat toBGR8(const cv::Mat& inputImage);

    // Convierte BGR a HSV
    static cv::Mat toHSV(const cv::Mat& inputImage);

    // Aplica un filtro de mediana
    static cv::Mat applyMedianBlur(
        const cv::Mat& inputImage,
        int kernelSize = 3
    );
};
