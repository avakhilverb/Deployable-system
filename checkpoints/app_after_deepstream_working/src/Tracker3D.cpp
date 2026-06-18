#include "Tracker3D.hpp"

Tracker3D::Tracker3D()
    :
    initialized_(false)
{
}

Tracker3D::~Tracker3D()
{
}

bool Tracker3D::initialize()
{
    initialized_ = true;

    return true;
}

Point3D Tracker3D::update(
    float x,
    float y)
{
    Point3D point;

    point.x = x;
    point.y = y;
    point.z = 0.0f;

    return point;
}
