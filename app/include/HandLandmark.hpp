#pragma once

#include <NvInfer.h>

#include <memory>
#include <string>
#include <vector>

class HandLandmark
{
public:

    HandLandmark();

    ~HandLandmark();

    bool initialize(
        const std::string& engine_path);

bool infer();

private:

    bool initialized_;

    nvinfer1::IRuntime* runtime_;
    nvinfer1::ICudaEngine* engine_;
    nvinfer1::IExecutionContext* context_;
};
