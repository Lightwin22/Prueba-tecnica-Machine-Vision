#include <iostream>
#include <filesystem>
#include <vector>
#include <map>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <stdexcept>

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include "ImageLoader.hpp"
#include "Preprocessor.hpp"
#include "Segmenter.hpp"

int main()
{
    std::cout << "RS2M - Machine Vision" << std::endl;
    std::cout << "OpenCV version: " << CV_VERSION << std::endl;

    const std::filesystem::path inputDirectory = "data/images";

    std::vector<ImageData> images =
        ImageLoader::loadImages(inputDirectory);

    std::sort(
        images.begin(),
        images.end(),
        [](const ImageData& a, const ImageData& b)
        {
            return a.relativePath.generic_string() <
                   b.relativePath.generic_string();
        }
    );

    std::cout << "\nTotal valid images: "
              << images.size() << std::endl;

    // Directorios de resultados
    const std::filesystem::path outputRoot = "output";

    const auto masksDir = outputRoot / "masks";
    const auto overlaysDir = outputRoot / "overlays";
    const auto preprocessingDir = outputRoot / "preprocessing";

    std::filesystem::create_directories(masksDir);
    std::filesystem::create_directories(overlaysDir);
    std::filesystem::create_directories(preprocessingDir);

    // Seleccionar cuatro imagenes de cada video
    std::map<std::string, int> selectedPerVideo;

    std::ofstream metricsCsv(outputRoot / "metrics.csv");

    if (!metricsCsv.is_open())
    {
        std::cerr << "Cannot create metrics.csv" << std::endl;
        return 1;
    }

    metricsCsv << "image,video,area_percent,regions\n";

    for (const auto& imageData : images)
    {
        std::string video =
            imageData.relativePath.parent_path().filename().string();

        if (video != "Video 1" && video != "Video 2")
        {
            continue;
        }

        if (selectedPerVideo[video] >= 4)
        {
            continue;
        }

        try
        {
            // ETAPA 1: Carga de imagen
            cv::Mat original =
                Preprocessor::toBGR8(imageData.image);

            // ETAPA 2: Preprocesamiento
            cv::Mat filtered =
                Preprocessor::applyMedianBlur(original, 3);

            cv::Mat hsv =
                Preprocessor::toHSV(filtered);

            // ETAPA 3: Segmentacion
            SegmentationResult result =
                Segmenter::segmentHSV(hsv, 100);

            // Nombre de salida
            std::string safeVideo = video;

            std::replace(
                safeVideo.begin(),
                safeVideo.end(),
                ' ',
                '_'
            );

            std::string outputName =
                safeVideo + "_" +
                imageData.relativePath.stem().string();

            // ETAPA 4: Guardar resultados

            // Guardar mascara
            if (!cv::imwrite(
                (masksDir / (outputName + "_mask.png")).string(),
                result.mask))
            {
                throw std::runtime_error("Cannot save mask");
            }

            // Crear superposicion verde
            cv::Mat coloredMask =
                cv::Mat::zeros(original.size(), original.type());

            coloredMask.setTo(
                cv::Scalar(0, 255, 0),
                result.mask
            );

            cv::Mat overlay;

            cv::addWeighted(
                filtered,
                0.75,
                coloredMask,
                0.25,
                0,
                overlay
            );

            if (!cv::imwrite(
                (overlaysDir / (outputName + "_overlay.png")).string(),
                overlay))
            {
                throw std::runtime_error("Cannot save overlay");
            }

            // Guardar evidencia del preprocesamiento
            std::vector<cv::Mat> channels;
            cv::split(hsv, channels);

            cv::imwrite(
                (preprocessingDir / (outputName + "_original.png")).string(),
                original
            );

            cv::imwrite(
                (preprocessingDir / (outputName + "_median.png")).string(),
                filtered
            );

            cv::imwrite(
                (preprocessingDir / (outputName + "_value.png")).string(),
                channels[2]
            );

            // ETAPA 5: Registrar metricas
            metricsCsv
                << video << "/"
                << imageData.relativePath.filename().string() << ","
                << video << ","
                << std::fixed << std::setprecision(4)
                << result.areaPercent << ","
                << result.regionCount << "\n";

            selectedPerVideo[video]++;

            std::cout
                << "\n[SEGMENTED] "
                << imageData.relativePath.generic_string()
                << " | Area: " << result.areaPercent << "%"
                << " | Regions: " << result.regionCount
                << std::endl;
        }
        catch (const std::exception& error)
        {
            std::cerr
                << "[ERROR] "
                << imageData.relativePath.generic_string()
                << ": " << error.what()
                << std::endl;
        }
    }

    metricsCsv.close();

    std::cout << "\n===== PROCESSING SUMMARY =====" << std::endl;

    std::cout << "Video 1: "
              << selectedPerVideo["Video 1"]
              << "/4 images" << std::endl;

    std::cout << "Video 2: "
              << selectedPerVideo["Video 2"]
              << "/4 images" << std::endl;

    std::cout << "\nResults saved in output/" << std::endl;

    return 0;
}
