
#include <iostream>
#include <filesystem>
#include <vector>

#include "ImageLoader.hpp"

#include <opencv2/core.hpp>

int main()
{
    std::cout << "RS2M - Machine Vision" << std::endl;
    std::cout << "OpenCV version: " << CV_VERSION << std::endl;

    // Directorio de entrada del dataset
    const std::filesystem::path inputDirectory = "data/images";

    // Cargar las imagenes mediante ImageLoader
    std::vector<ImageData> images =
        ImageLoader::loadImages(inputDirectory);

    // Mostrar cantidad de imagenes cargadas
    std::cout << "\nTotal valid images: "
              << images.size() << std::endl;

    return 0;
}
