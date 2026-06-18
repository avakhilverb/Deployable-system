cmake_minimum_required(VERSION 3.10)

project(deployable_system_app)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)

find_package(OpenCV REQUIRED)

pkg_check_modules(
    GST REQUIRED
    gstreamer-1.0
)

include_directories(
    include
    ${GST_INCLUDE_DIRS}
    ${OpenCV_INCLUDE_DIRS}
    /opt/nvidia/deepstream/deepstream/sources/includes

    /usr/include/aarch64-linux-gnu
    /usr/local/cuda-10.2/targets/aarch64-linux/include
)

link_directories(
    ${GST_LIBRARY_DIRS}
    /opt/nvidia/deepstream/deepstream/lib

    /usr/lib/aarch64-linux-gnu
    /usr/local/cuda-10.2/targets/aarch64-linux/lib
)

add_executable(

    deployable_system_app

    src/main.cpp
    src/Pipeline.cpp

    src/InferenceManager.cpp
    src/Tracker3D.cpp
    src/Triangulator.cpp
    src/CalibrationManager.cpp
    src/HandLandmark.cpp
    src/PalmDetector.cpp
)

target_link_libraries(

    deployable_system_app

    ${GST_LIBRARIES}
    ${OpenCV_LIBS}

    nvdsgst_meta
    nvds_meta

    nvinfer
    nvinfer_plugin

    nvbufsurface

    cudart
)
