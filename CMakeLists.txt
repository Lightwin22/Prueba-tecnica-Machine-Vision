cmake_minimum_required(VERSION 3.16)

project(RS2M_Segmentation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(rs2m_segmenter src/main.cpp src/segmentation.cpp)

target_include_directories(rs2m_segmenter PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(rs2m_segmenter PRIVATE ${OpenCV_LIBS})
