#pragma once

#include "Tracker3D.hpp"

class Triangulator
{
public:

    Triangulator();

    ~Triangulator();

    bool initialize();

    Point3D triangulate(
        float x1,
        float y1,
        float x2,
        float y2);

private:

    bool initialized_;
};
