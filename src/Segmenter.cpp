#include "Segmenter.hpp"

#include <opencv2/imgproc.hpp>
#include <stdexcept>

SegmentationResult Segmenter::segmentHSV(
    const cv::Mat& hsvImage,
    int minComponentArea)
{
    if (hsvImage.empty())
    {
        throw std::invalid_argument("HSV image is empty");
    }

    if (hsvImage.channels() != 3 ||
        hsvImage.depth() != CV_8U)
    {
        throw std::invalid_argument("Invalid HSV image");
    }

    if (minComponentArea < 1)
    {
        throw std::invalid_argument("Invalid minimum area");
    }

    // 1. Detectar tonalidades rojas y anaranjadas
    cv::Mat mask1;
    cv::Mat mask2;

    cv::inRange(
        hsvImage,
        cv::Scalar(0, 70, 140),
        cv::Scalar(35, 255, 255),
        mask1
    );

    cv::inRange(
        hsvImage,
        cv::Scalar(170, 70, 140),
        cv::Scalar(179, 255, 255),
        mask2
    );

    // 2. Combinar ambos rangos
    cv::Mat mask;

    cv::bitwise_or(mask1, mask2, mask);

    // 3. Definir region de interes (ROI)
int roiLeft = static_cast<int>(hsvImage.cols * 0.36);
int roiRight = static_cast<int>(hsvImage.cols * 0.47);

cv::Mat roi = cv::Mat::zeros(
    hsvImage.size(),
    CV_8UC1
);

roi(
    cv::Rect(
        roiLeft,
        0,
        roiRight - roiLeft,
        hsvImage.rows
    )
).setTo(255);

// Conservar solamente los pixeles dentro de la ROI
cv::bitwise_and(mask, roi, mask);

    // 3. Eliminar ruido pequeño
    cv::Mat openingKernel =
        cv::getStructuringElement(
            cv::MORPH_ELLIPSE,
            cv::Size(3, 3)
        );

    cv::morphologyEx(
        mask,
        mask,
        cv::MORPH_OPEN,
        openingKernel
    );

    // 4. Unir discontinuidades verticales
    cv::Mat closingKernel =
        cv::getStructuringElement(
            cv::MORPH_RECT,
            cv::Size(
                3,
                (hsvImage.rows / 125) | 1)
        );

    cv::morphologyEx(
        mask,
        mask,
        cv::MORPH_CLOSE,
        closingKernel
    );

    // 5. Detectar componentes conectados
cv::Mat labels;
cv::Mat stats;
cv::Mat centroids;

int totalLabels = cv::connectedComponentsWithStats(
    mask,
    labels,
    stats,
    centroids,
    8,
    CV_32S
);

SegmentationResult result;

result.mask = cv::Mat::zeros(
    mask.size(),
    CV_8UC1
);

// 6. Filtrar componentes por geometria
for (int i = 1; i < totalLabels; i++)
{
    int area = stats.at<int>(i, cv::CC_STAT_AREA);
    int x = stats.at<int>(i, cv::CC_STAT_LEFT);
    int y = stats.at<int>(i, cv::CC_STAT_TOP);
    int width = stats.at<int>(i, cv::CC_STAT_WIDTH);
    int height = stats.at<int>(i, cv::CC_STAT_HEIGHT);

    double centerX = centroids.at<double>(i, 0);

    double aspectRatio =
        static_cast<double>(height) / width;

    bool validArea = area >= minComponentArea;

    bool validHeight =
        height >= hsvImage.rows * 0.20;

    bool validWidth =
        width <= hsvImage.cols * 0.07;

    bool validShape =
        aspectRatio >= 4.0;

    bool validPosition =
    centerX >= hsvImage.cols * 0.36 &&
    centerX <= hsvImage.cols * 0.47;

    if (validArea && validHeight &&
        validWidth && validShape && validPosition)
    {
        cv::Mat component = (labels == i);

        result.mask.setTo(255, component);

        result.regionCount++;
    }
}

// 7. Calcular porcentaje segmentado
double segmentedPixels =
    cv::countNonZero(result.mask);

double totalPixels =
    static_cast<double>(result.mask.rows) *
    result.mask.cols;

result.areaPercent =
    (segmentedPixels / totalPixels) * 100.0;

return result;
}
