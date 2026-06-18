#pragma once

#include <string>
#include <vector>

#include "CameraConfig.hpp"

class RTSPManager
{
public:

    explicit RTSPManager(
        const std::vector<CameraConfig>& cameras);

    bool initialize();

private:

    std::vector<CameraConfig> cameras_;
};
