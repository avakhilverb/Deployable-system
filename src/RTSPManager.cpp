#include "RTSPManager.hpp"

#include <iostream>

RTSPManager::RTSPManager(
    const std::vector<CameraConfig>& cameras)
    :
    cameras_(cameras)
{
}

bool RTSPManager::initialize()
{
    std::cout
        << "\nInitializing RTSP sources...\n";

    for(const auto& cam : cameras_)
    {
        std::cout
            << "Camera "
            << cam.id
            << " : "
            << cam.name
            << " -> "
            << cam.rtsp_url
            << "\n";
    }

    return true;
}
