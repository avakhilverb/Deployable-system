#pragma once

#include <string>

struct CameraConfig
{
    int id;

    std::string name;

    std::string rtsp_url;

    float height_m;

    float tilt_deg;
};
