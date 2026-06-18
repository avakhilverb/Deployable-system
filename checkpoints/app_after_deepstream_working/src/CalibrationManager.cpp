#include "CalibrationManager.hpp"

CalibrationManager::CalibrationManager()
    :
    initialized_(false)
{
}

CalibrationManager::~CalibrationManager()
{
}

bool CalibrationManager::initialize()
{
    initialized_ = true;

    return true;
}

bool CalibrationManager::loadCalibration()
{
    return true;
}

bool CalibrationManager::saveCalibration()
{
    return true;
}
