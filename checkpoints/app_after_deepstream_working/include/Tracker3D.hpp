#pragma once

struct Point3D
{
    float x;
    float y;
    float z;
};

class Tracker3D
{
public:

    Tracker3D();

    ~Tracker3D();

    bool initialize();

    Point3D update(
        float x,
        float y);

private:

    bool initialized_;
};
