#include "PalmDetector.hpp"

#include <fstream>
#include <iostream>

#include <cuda_runtime_api.h>
#include <NvInferPlugin.h>

class PalmLogger :
    public nvinfer1::ILogger
{
public:

    void log(
        Severity severity,
        const char* msg) noexcept override
    {
        if(severity <= Severity::kWARNING)
        {
            std::cout
                << msg
                << std::endl;
        }
    }
};

static PalmLogger gPalmLogger;

PalmDetector::PalmDetector()
    :
    initialized_(false),
    runtime_(nullptr),
    engine_(nullptr),
    context_(nullptr),
    inputCPU_(nullptr),
    outputCPU_(nullptr)
{
}

PalmDetector::~PalmDetector()
{
    if(buffers_[0])
        cudaFree(buffers_[0]);

    if(buffers_[1])
        cudaFree(buffers_[1]);

    delete[] inputCPU_;
    delete[] outputCPU_;

    if(context_)
        context_->destroy();

    if(engine_)
        engine_->destroy();

    if(runtime_)
        runtime_->destroy();
}

bool PalmDetector::initialize(
    const std::string& enginePath)
{
    std::ifstream file(
        enginePath,
        std::ios::binary);

    if(!file)
    {
        std::cout
            << "Palm engine open failed"
            << std::endl;

        return false;
    }

    file.seekg(
        0,
        std::ios::end);

    size_t size =
        file.tellg();

    file.seekg(
        0,
        std::ios::beg);

    std::vector<char> data(
        size);

    file.read(
        data.data(),
        size);

initLibNvInferPlugins(
    &gPalmLogger,
    "");

    runtime_ =
        nvinfer1::createInferRuntime(
            gPalmLogger);

engine_ =
    runtime_->deserializeCudaEngine(
        data.data(),
        size);

if(!engine_)
{
    std::cout
        << "Palm engine deserialize failed"
        << std::endl;

    return false;
}

context_ =
    engine_->createExecutionContext();

if(!context_)
{
    std::cout
        << "Palm context creation failed"
        << std::endl;

    return false;
}

    inputIndex_ =
        engine_->getBindingIndex(
            "input");

    outputIndex_ =
        engine_->getBindingIndex(
            "pdscore_boxx_boxy_boxsize_kp0x_kp0y_kp2x_kp2y");

    inputCPU_ =
        new float[INPUT_SIZE];

    outputCPU_ =
        new float[OUTPUT_SIZE];

    cudaMalloc(
        &buffers_[inputIndex_],
        INPUT_SIZE * sizeof(float));

    cudaMalloc(
        &buffers_[outputIndex_],
        OUTPUT_SIZE * sizeof(float));

    initialized_ = true;

    std::cout
        << "Palm detector loaded"
        << std::endl;

    return true;
}

bool PalmDetector::detect(
    const cv::Mat& frame,
    PalmDetection& det)
{
    if(!initialized_)
    {
        return false;
    }

    cv::Mat resized;

    cv::resize(
        frame,
        resized,
        cv::Size(192,192));

    cv::cvtColor(
        resized,
        resized,
        cv::COLOR_BGR2RGB);

    for(int y=0;y<192;y++)
    {
        for(int x=0;x<192;x++)
        {
            cv::Vec3b pixel =
                resized.at<cv::Vec3b>(y,x);

            inputCPU_[
                0*192*192 +
                y*192 + x]
                = pixel[0] / 255.0f;

            inputCPU_[
                1*192*192 +
                y*192 + x]
                = pixel[1] / 255.0f;

            inputCPU_[
                2*192*192 +
                y*192 + x]
                = pixel[2] / 255.0f;
        }
    }

    cudaMemcpy(
        buffers_[inputIndex_],
        inputCPU_,
        INPUT_SIZE*sizeof(float),
        cudaMemcpyHostToDevice);

    bool ok =
        context_->enqueueV2(
            buffers_,
            0,
            nullptr);

    if(!ok)
    {
        return false;
    }

    cudaMemcpy(
        outputCPU_,
        buffers_[outputIndex_],
        OUTPUT_SIZE*sizeof(float),
        cudaMemcpyDeviceToHost);

    float bestScore =
        -999.0f;

    int bestIdx =
        0;

    for(int i=0;i<2016;i++)
    {
        float score =
            outputCPU_[i*8];

        if(score > bestScore)
        {
            bestScore =
                score;

            bestIdx =
                i;
        }
    }

    float* d =
        outputCPU_ +
        bestIdx * 8;

    det.score =
        bestScore;

    det.cx =
        d[1] * frame.cols;

    det.cy =
        d[2] * frame.rows;

    det.boxSize =
        d[3] * frame.cols;

    det.kp0x =
        d[4] * frame.cols;

    det.kp0y =
        d[5] * frame.rows;

    det.kp2x =
        d[6] * frame.cols;

    det.kp2y =
        d[7] * frame.rows;

    return true;
}
