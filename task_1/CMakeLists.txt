cmake_minimum_required(VERSION 3.16)

project(task_1 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
find_package(fmt REQUIRED)

add_executable(main
    src/main.cpp
    src/detector.cpp
    src/solver.cpp
)

target_include_directories(main PRIVATE include)

target_link_libraries(main PRIVATE
    opencv_core
    opencv_imgproc
    opencv_geometry
    opencv_videoio
    opencv_highgui
    fmt::fmt
)
