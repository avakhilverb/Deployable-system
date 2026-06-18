#include "Triangulator.hpp"

Triangulator::Triangulator()
    :
    initialized_(false)
{
}

Triangulator::~Triangulator()
{
}

bool Triangulator::initialize()
{
    initialized_ = true;

    return true;
}

Point3D Triangulator::triangulate(
    float x1,
    float y1,
    float x2,
    float y2)
{
    Point3D point;

    point.x = (x1 + x2) * 0.5f;
    point.y = (y1 + y2) * 0.5f;
    point.z = 100.0f;

    return point;
}
