#pragma once

#include <vector>

struct Detection
{
    float x;
    float y;
    float confidence;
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
