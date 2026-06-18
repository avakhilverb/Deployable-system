#pragma once

#include <unordered_map>

struct Point3D
{
    float x;
    float y;
    float z;
};

struct Track
{
    uint64_t id;

    float x;
    float y;

    int age;
};

class Tracker3D
{
public:

    Tracker3D();

    ~Tracker3D();

    bool initialize();

    Track update(
        uint64_t id,
        float x,
        float y);

private:

    bool initialized_;

    std::unordered_map<uint64_t, Track> tracks_;
};
