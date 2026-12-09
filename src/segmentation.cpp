#include "segmentation.hpp"
#include <opencv2/imgproc.hpp>
#include <algorithm>
#include <cmath>
#include <vector>

Segmentation segment(const cv::Mat& bgr, const Parameters& p) {
    cv::Mat hsv, low, high, color;
    cv::cvtColor(bgr, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, cv::Scalar(0, p.saturation_min, p.value_min),
                cv::Scalar(p.hue_max, 255, 255), low);
    cv::inRange(hsv, cv::Scalar(p.hue_wrap, p.saturation_min, p.value_min),
                cv::Scalar(179, 255, 255), high);
    cv::bitwise_or(low, high, color);

    // Saturated subtraction avoids unsigned overflow in R - G and R - B.
    std::vector<cv::Mat> channels;
    cv::split(bgr, channels);
    cv::Mat rg, rb, dominant;
    cv::subtract(channels[2], channels[1], rg);
    cv::subtract(channels[2], channels[0], rb);
    cv::compare(rg, p.red_excess, rg, cv::CMP_GE);
    cv::compare(rb, p.red_excess, rb, cv::CMP_GE);
    cv::bitwise_and(rg, rb, dominant);
    cv::bitwise_and(color, dominant, color);

    // Kernel scales with resolution, not with the position of the object.
    int k = std::max(3, static_cast<int>(std::round(std::min(bgr.rows, bgr.cols) * p.morphology_ratio)) | 1);
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, {k, k});
    cv::morphologyEx(color, color, cv::MORPH_CLOSE, kernel);
    cv::morphologyEx(color, color, cv::MORPH_OPEN, kernel);

    // Keep a vertical strip centred on the column containing the most red pixels.
    // Its width is relative to the image, not a fixed position or per-frame ROI.
    cv::Mat projection;
    cv::reduce(color, projection, 0, cv::REDUCE_SUM, CV_32S);
    double peak = 0;
    cv::Point peakPosition;
    cv::minMaxLoc(projection, nullptr, &peak, nullptr, &peakPosition);
    if (peak > 0) {
        const int halfWidth = std::max(1, static_cast<int>(std::round(bgr.cols * 0.025)));
        const int left = std::max(0, peakPosition.x - halfWidth);
        const int right = std::min(bgr.cols, peakPosition.x + halfWidth + 1);
        if (left > 0) color.colRange(0, left).setTo(0);
        if (right < bgr.cols) color.colRange(right, bgr.cols).setTo(0);
    }
    // Bridge short vertical gaps caused by cooling and uneven brightness.
    int verticalSize = std::max(3, static_cast<int>(std::round(bgr.rows * 0.012)) | 1);
    cv::Mat vertical = cv::getStructuringElement(cv::MORPH_RECT, {1, verticalSize});
    cv::morphologyEx(color, color, cv::MORPH_CLOSE, vertical);

    cv::Mat labels, stats, centroids;
    int count = cv::connectedComponentsWithStats(color, labels, stats, centroids, 8, CV_32S);
    int best = -1, bestArea = 0;
    const double minArea = bgr.total() * p.min_area_ratio;
    for (int i = 1; i < count; ++i) {
        int area = stats.at<int>(i, cv::CC_STAT_AREA);
        int width = stats.at<int>(i, cv::CC_STAT_WIDTH);
        int height = stats.at<int>(i, cv::CC_STAT_HEIGHT);
        if (area >= minArea && height >= bgr.rows * p.min_height_ratio &&
            static_cast<double>(height) / width >= p.min_aspect && area > bestArea) {
            best = i;
            bestArea = area;
        }
    }
    Segmentation result;
    result.mask = cv::Mat::zeros(bgr.size(), CV_8U);
    if (best >= 0) {
        cv::compare(labels, best, result.mask, cv::CMP_EQ);
        // Accept darker red only near the selected component; no per-frame ROI.
        cv::Mat weakLow, weakHigh, weak, nearObject;
        const int weakValue = std::max(0, p.value_min * 2 / 3);
        cv::inRange(hsv, cv::Scalar(0, p.saturation_min, weakValue),
                    cv::Scalar(p.hue_max, 255, 255), weakLow);
        cv::inRange(hsv, cv::Scalar(p.hue_wrap, p.saturation_min, weakValue),
                    cv::Scalar(179, 255, 255), weakHigh);
        cv::bitwise_or(weakLow, weakHigh, weak);
        cv::bitwise_and(weak, dominant, weak);
        int proximityHeight = std::max(3, static_cast<int>(std::round(bgr.rows * 0.10)) | 1);
        cv::Mat proximityKernel = cv::getStructuringElement(cv::MORPH_RECT, {1, proximityHeight});
        cv::dilate(result.mask, nearObject, proximityKernel);
        cv::bitwise_and(weak, nearObject, weak);
        cv::bitwise_or(result.mask, weak, result.mask);
        cv::morphologyEx(result.mask, result.mask, cv::MORPH_CLOSE, vertical);

        // Fill only enclosed holes using the background connected to the border.
        cv::Mat padded, background;
        cv::copyMakeBorder(result.mask, padded, 1, 1, 1, 1, cv::BORDER_CONSTANT, 0);
        background = padded.clone();
        cv::floodFill(background, cv::Point(0, 0), 255);
        cv::bitwise_not(background, background);
        cv::bitwise_or(padded, background, padded);
        result.mask = padded(cv::Rect(1, 1, bgr.cols, bgr.rows)).clone();

        // Weak pixels can be disconnected: retain only the component containing the seed.
        cv::Mat finalLabels, finalStats, finalCentroids;
        cv::connectedComponentsWithStats(result.mask, finalLabels, finalStats, finalCentroids, 8, CV_32S);
        cv::Point seed;
        cv::Mat seedMask = (labels == best);
        cv::findNonZero(seedMask, nearObject);
        seed = nearObject.at<cv::Point>(0);
        int finalLabel = finalLabels.at<int>(seed);
        cv::compare(finalLabels, finalLabel, result.mask, cv::CMP_EQ);
        result.regions = 1;
        result.area = cv::countNonZero(result.mask);
    }
    return result;
}
