
cmake_minimum_required(VERSION 3.20)

project(RS2M_MachineVision LANGUAGES CXX)

# Utilizar el estandar C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Busco las bibliotecas que son necesarias de OpenCV par las imag
find_package(OpenCV REQUIRED COMPONENTS
    core
    imgproc
    imgcodecs
)

# creo el ejecutable
add_executable(rs2m_segmenter
    src/main.cpp
)

# Directorios de cabeceras
target_include_directories(rs2m_segmenter PRIVATE
    ${OpenCV_INCLUDE_DIRS}
)

# Vinculo bibliotecas
target_link_libraries(rs2m_segmenter PRIVATE
    ${OpenCV_LIBS}
)

# Advertencias del compilador
if(MSVC)
    target_compile_options(rs2m_segmenter PRIVATE /W4 /permissive-)
endif()
