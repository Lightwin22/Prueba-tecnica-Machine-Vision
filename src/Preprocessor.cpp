#include "Preprocessor.hpp"
#include <opencv2/imgproc.hpp>
#include <stdexcept>

cv::Mat Preprocessor::toBGR8(const cv::Mat& inputImage)
{
    // Validar imagen vacia
    if (inputImage.empty())
    {
        throw std::invalid_argument("Input image is empty");
    }

    cv::Mat image8;

    // Normalizar profundidad
    if (inputImage.depth() == CV_8U)
    {
        image8 = inputImage;
    }
    else if (inputImage.depth() == CV_16U)
    {
        inputImage.convertTo(
            image8,
            CV_8U,
            255.0 / 65535.0
        );
    }
    else
    {
        throw std::invalid_argument(
            "Unsupported image depth"
        );
    }

    cv::Mat bgrImage;

    // Normalizar cantidad de canales
    switch (image8.channels())
    {
        case 1:
            cv::cvtColor(
                image8,
                bgrImage,
                cv::COLOR_GRAY2BGR
            );
            break;

        case 3:
            bgrImage = image8.clone();
            break;

        case 4:
            cv::cvtColor(
                image8,
                bgrImage,
                cv::COLOR_BGRA2BGR
            );
            break;

        default:
            throw std::invalid_argument(
                "Unsupported number of channels"
            );
    }

    return bgrImage;
}


cv::Mat Preprocessor::toHSV(const cv::Mat& inputImage)
{
    cv::Mat bgrImage = toBGR8(inputImage);

    cv::Mat hsvImage;

    cv::cvtColor(
        bgrImage,
        hsvImage,
        cv::COLOR_BGR2HSV
    );

    return hsvImage;
}


cv::Mat Preprocessor::applyMedianBlur(
    const cv::Mat& inputImage,
    int kernelSize)
{
    if (kernelSize < 3 || kernelSize % 2 == 0)
    {
        throw std::invalid_argument(
            "Kernel size must be odd and >= 3"
        );
    }

    cv::Mat bgrImage = toBGR8(inputImage);

    cv::Mat filteredImage;

    cv::medianBlur(
        bgrImage,
        filteredImage,
        kernelSize
    );

    return filteredImage;
}
