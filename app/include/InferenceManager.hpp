#pragma once

#include <cstdint>
#include <vector>

struct Detection
{
    uint64_t id;

    float x;
    float y;

    float width;
    float height;

    float confidence;

    int camera_id;
};

class InferenceManager
{
public:

    InferenceManager();

    ~InferenceManager();

    bool initialize();

    std::vector<Detection> runInference();

private:

    bool initialized_;
};
