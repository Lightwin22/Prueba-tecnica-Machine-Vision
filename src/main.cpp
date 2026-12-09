#include "segmentation.hpp"
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace fs = std::filesystem;

static void help() {
    std::cout << "Uso: rs2m_segmenter [--input DIR] [--output DIR] [--hue-max N] [--hue-wrap N] "
                 "[--saturation-min N] [--value-min N] [--red-excess N] [--min-area-ratio F] "
                 "[--min-height-ratio F] [--min-aspect F] [--morphology-ratio F]\n";
}
static std::string csvQuote(const std::string& s) {
    std::string out = "\"";
    for (char c : s) { if (c == '"') out += '"'; out += c; }
    return out + '"';
}
int main(int argc, char** argv) {
    try {
        fs::path input = "data/images", output = "output";
        Parameters p;
        for (int i = 1; i < argc; ++i) {
            std::string key = argv[i];
            if (key == "--help") { help(); return 0; }
            if (i + 1 >= argc) throw std::runtime_error("Falta valor para " + key);
            std::string value = argv[++i];
            size_t used = 0;
            if (key == "--input") input = value;
            else if (key == "--output") output = value;
            else {
                double n = std::stod(value, &used);
                if (used != value.size() || !std::isfinite(n)) throw std::runtime_error("Valor invalido: " + value);
                auto integer = [&]() { if (n != std::floor(n) || n < 0 || n > 255) throw std::runtime_error("Entero fuera de rango: " + value); return static_cast<int>(n); };
                if (key == "--hue-max") p.hue_max = integer();
                else if (key == "--hue-wrap") p.hue_wrap = integer();
                else if (key == "--saturation-min") p.saturation_min = integer();
                else if (key == "--value-min") p.value_min = integer();
                else if (key == "--red-excess") p.red_excess = integer();
                else if (key == "--min-area-ratio") p.min_area_ratio = n;
                else if (key == "--min-height-ratio") p.min_height_ratio = n;
                else if (key == "--min-aspect") p.min_aspect = n;
                else if (key == "--morphology-ratio") p.morphology_ratio = n;
                else throw std::runtime_error("Opcion desconocida: " + key);
            }
        }
        if (p.hue_max > 179 || p.hue_wrap > 179 || p.hue_max >= p.hue_wrap || p.min_area_ratio < 0 || p.min_area_ratio > 1 || p.min_height_ratio < 0 || p.min_height_ratio > 1 || p.min_aspect <= 0 || p.morphology_ratio <= 0 || p.morphology_ratio > 0.1)
            throw std::runtime_error("Parametros fuera de rango");
        if (!fs::is_directory(input)) throw std::runtime_error("Directorio de entrada inexistente");
        fs::path inCanonical = fs::weakly_canonical(input), outCanonical = fs::weakly_canonical(output);
        auto rel = outCanonical.lexically_relative(inCanonical);
        if (rel.empty() || *rel.begin() != "..") throw std::runtime_error("La salida no puede estar dentro de la entrada");
        fs::create_directories(output);
        std::ofstream csv(output / "metricas.csv");
        if (!csv) throw std::runtime_error("No se pudo crear metricas.csv");
        csv << "imagen,ancho,alto,area_px,area_porcentaje,regiones,tiempo_ms\n";
        std::vector<fs::path> files;
        for (const auto& entry : fs::recursive_directory_iterator(input))
            if (entry.is_regular_file()) files.push_back(entry.path());
        std::sort(files.begin(), files.end());
        int ok = 0, errors = 0;
        for (const auto& path : files) {
            try {
                std::string ext = path.extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c){return static_cast<char>(std::tolower(c));});
                if (ext != ".png") { std::cerr << "Formato omitido: " << path << '\n'; ++errors; continue; }
                cv::Mat image = cv::imread(path.string(), cv::IMREAD_UNCHANGED);
                if (image.empty() || image.type() != CV_8UC3 || image.cols <= 0 || image.rows <= 0) {
                    std::cerr << "Imagen ilegible o incompatible (se requiere PNG BGR 8 bits, 3 canales): " << path << '\n'; ++errors; continue;
                }
                auto start = std::chrono::steady_clock::now();
                Segmentation result = segment(image, p);
                double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
                cv::Mat overlay = image.clone(), tint(image.size(), image.type(), cv::Scalar(0, 255, 0)), blended;
                cv::addWeighted(image, 0.55, tint, 0.45, 0, blended);
                blended.copyTo(overlay, result.mask);
                fs::path relative = path.lexically_relative(input);
                fs::path dir = output / relative.parent_path();
                fs::create_directories(dir);
                if (!cv::imwrite((dir / (path.stem().string() + "_mask.png")).string(), result.mask) ||
                    !cv::imwrite((dir / (path.stem().string() + "_overlay.png")).string(), overlay))
                    throw std::runtime_error("No se pudo escribir imagen de salida");
                csv << csvQuote(relative.generic_string()) << ',' << image.cols << ',' << image.rows << ',' << result.area << ','
                    << std::fixed << std::setprecision(6) << 100.0 * result.area / image.total() << ',' << result.regions << ',' << std::setprecision(3) << ms << '\n';
                if (!csv) throw std::runtime_error("Error escribiendo CSV");
                ++ok;
            } catch (const std::exception& e) { std::cerr << path << ": " << e.what() << '\n'; ++errors; }
        }
        std::cout << "Procesadas: " << ok << "; errores u omisiones: " << errors << '\n';
        return errors || !ok ? 1 : 0;
    } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << '\n'; help(); return 1; }
}
