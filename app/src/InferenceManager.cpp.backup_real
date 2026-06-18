#include "InferenceManager.hpp"

#include <iostream>

InferenceManager::InferenceManager()
    :
    initialized_(false)
{
}

InferenceManager::~InferenceManager()
{
}

bool InferenceManager::initialize()
{
    initialized_ = true;

    std::cout
        << "InferenceManager initialized"
        << std::endl;

    return true;
}

std::vector<Detection>
InferenceManager::runInference()
{
    std::vector<Detection> detections;

    Detection d;

    d.x = 100.0f;
    d.y = 200.0f;
    d.confidence = 0.95f;

    detections.push_back(d);

    return detections;
}
