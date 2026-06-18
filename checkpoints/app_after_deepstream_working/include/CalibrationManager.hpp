#pragma once

class CalibrationManager
{
public:

    CalibrationManager();

    ~CalibrationManager();

    bool initialize();

    bool loadCalibration();

    bool saveCalibration();

private:

    bool initialized_;
};
