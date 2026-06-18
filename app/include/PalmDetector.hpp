#pragma once

#include <NvInfer.h>
#include <opencv2/opencv.hpp>

#include <string>
#include <vector>

struct PalmDetection
{
    float cx;
    float cy;
    float boxSize;

    float kp0x;
    float kp0y;

    float kp2x;
    float kp2y;

    float score;
};

class PalmDetector
{
public:

    PalmDetector();

    ~PalmDetector();

    bool initialize(
        const std::string& enginePath);

    bool detect(
        const cv::Mat& frame,
        PalmDetection& detection);

private:

    bool initialized_;

    nvinfer1::IRuntime* runtime_;
    nvinfer1::ICudaEngine* engine_;
    nvinfer1::IExecutionContext* context_;

    void* buffers_[2];

    float* inputCPU_;
    float* outputCPU_;

    int inputIndex_;
    int outputIndex_;

    static const int INPUT_SIZE =
        3 * 192 * 192;

    static const int OUTPUT_SIZE =
        2016 * 8;
};

