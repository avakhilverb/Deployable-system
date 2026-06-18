cmake_minimum_required(VERSION 3.10)

project(deployable_system)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)

pkg_check_modules(
    GST REQUIRED
    gstreamer-1.0
)

include_directories(
    include
    ${GST_INCLUDE_DIRS}
)

link_directories(
    ${GST_LIBRARY_DIRS}
)

add_executable(

    deployable_system

    src/main.cpp
    src/CameraConfig.cpp
    src/RTSPManager.cpp
    src/DeepStreamPipeline.cpp
)

target_link_libraries(

    deployable_system

    ${GST_LIBRARIES}
)
