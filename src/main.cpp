#include <opencv2/opencv.hpp>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

int main()
{
    const fs::path input = "data/images";

    if (!fs::is_directory(input)) {
        std::cerr << "Input directory not found\n";
        return 1;
    }

    for (const auto& entry : fs::recursive_directory_iterator(input))
    {
        if (!entry.is_regular_file())
            continue;

        cv::Mat image = cv::imread(
            entry.path().string(),
            cv::IMREAD_UNCHANGED
        );

        if (image.empty()) {
            std::cerr << "Cannot read: "
                      << entry.path() << '\n';
            continue;
        }

        std::cout << "File: " << entry.path() << '\n';
        std::cout << "Width: " << image.cols << '\n';
        std::cout << "Height: " << image.rows << '\n';
        std::cout << "Channels: " << image.channels() << '\n';
        std::cout << "Bit depth: "
                  << image.elemSize1() * 8 << '\n';
        std::cout << "--------------------\n";
    }

    return 0;
}
