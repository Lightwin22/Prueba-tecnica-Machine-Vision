
#include "ImageLoader.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <opencv2/imgcodecs.hpp>

namespace
{
    // Verifica si la extension corresponde a una imagen compatible.
    bool isSupportedExtension(const std::filesystem::path& path)
    {
        std::string extension = path.extension().string();

        std::transform(
            extension.begin(),
            extension.end(),
            extension.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(std::tolower(c));
            }
        );

        return extension == ".png" ||
               extension == ".jpg" ||
               extension == ".jpeg" ||
               extension == ".bmp" ||
               extension == ".tif" ||
               extension == ".tiff";
    }

    // Convierte la profundidad de OpenCV a texto.
    std::string getDepthName(int depth)
    {
        switch (depth)
        {
            case CV_8U:  return "8-bit unsigned";
            case CV_16U: return "16-bit unsigned";
            case CV_16S: return "16-bit signed";
            case CV_32F: return "32-bit float";
            case CV_64F: return "64-bit float";
            default:     return "Unknown";
        }
    }
}

// Implementacion del metodo de carga.
std::vector<ImageData> ImageLoader::loadImages(
    const std::filesystem::path& inputDirectory)
{
    std::vector<ImageData> images;
    std::vector<std::filesystem::path> imagePaths;

    // Verificar que la carpeta exista.
    if (!std::filesystem::exists(inputDirectory) ||
        !std::filesystem::is_directory(inputDirectory))
    {
        std::cerr << "[ERROR] Input directory does not exist: "
                  << inputDirectory << std::endl;

        return images;
    }

    // Recorrer todas las subcarpetas.
    try
    {
        for (const auto& entry :
             std::filesystem::recursive_directory_iterator(inputDirectory))
        {
            if (!entry.is_regular_file())
                continue;

            if (isSupportedExtension(entry.path()))
                imagePaths.push_back(entry.path());
        }
    }
    catch (const std::filesystem::filesystem_error& error)
    {
        std::cerr << "[WARNING] Directory traversal error: "
                  << error.what() << std::endl;
    }

    // Ordenar para obtener resultados reproducibles.
    std::sort(imagePaths.begin(), imagePaths.end());

    // Procesar individualmente cada imagen.
    for (const auto& path : imagePaths)
    {
        try
        {
            cv::Mat image = cv::imread(
                path.string(),
                cv::IMREAD_UNCHANGED
            );

            // Comprobar que la imagen se haya cargado.
            if (image.empty())
            {
                std::cerr << "[WARNING] Could not read: "
                          << path << std::endl;
                continue;
            }

            // Validar dimensiones.
            if (image.rows <= 0 || image.cols <= 0)
            {
                std::cerr << "[WARNING] Invalid dimensions: "
                          << path << std::endl;
                continue;
            }

            // Validar cantidad de canales.
            int channels = image.channels();

            if (channels != 1 && channels != 3 && channels != 4)
            {
                std::cerr << "[WARNING] Unsupported channels: "
                          << channels << " | " << path << std::endl;
                continue;
            }

            // Validar profundidad de bits.
            int depth = image.depth();

            if (depth != CV_8U && depth != CV_16U)
            {
                std::cerr << "[WARNING] Unsupported bit depth: "
                          << getDepthName(depth) << " | " << path
                          << std::endl;
                continue;
            }

            // Almacenar la imagen validada.
            ImageData data;

            data.relativePath = path.lexically_relative(inputDirectory);
            data.image = image;

            std::cout << "[OK] "
                      << data.relativePath
                      << " | " << image.cols << "x" << image.rows
                      << " | Channels: " << channels
                      << " | Depth: " << getDepthName(depth)
                      << std::endl;

            images.push_back(data);
        }
        catch (const cv::Exception& error)
        {
            std::cerr << "[WARNING] OpenCV error: "
                      << error.what() << std::endl;
        }
        catch (const std::exception& error)
        {
            std::cerr << "[WARNING] Image processing error: "
                      << error.what() << std::endl;
        }
    }

    return images;
}
