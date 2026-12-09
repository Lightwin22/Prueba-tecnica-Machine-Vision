
#pragma once

#include <filesystem>
#include <vector>
#include <opencv2/core.hpp>

// Estructura que almacena los datos de cada imagen
struct ImageData
{
    std::filesystem::path relativePath;
    cv::Mat image;
};

// Clase encargada de cargar las imagenes
class ImageLoader
{
public:

    static std::vector<ImageData> loadImages(
        const std::filesystem::path& inputDirectory
    );
};


