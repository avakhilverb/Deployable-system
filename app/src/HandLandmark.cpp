#include "HandLandmark.hpp"

#include <fstream>
#include <iostream>
#include <vector>
#include <cuda_runtime_api.h>

#include <cstdlib>
#include <opencv2/opencv.hpp>
#include <cuda_runtime.h>

class Logger :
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
                << "[TensorRT] "
                << msg
                << std::endl;
        }
    }
};

static Logger gLogger;

HandLandmark::HandLandmark()
    :
    initialized_(false),
    runtime_(nullptr),
    engine_(nullptr),
    context_(nullptr)
{
}

HandLandmark::~HandLandmark()
{
    if(context_)
        context_->destroy();

    if(engine_)
        engine_->destroy();

    if(runtime_)
        runtime_->destroy();
}

bool HandLandmark::initialize(
    const std::string& engine_path)
{
    std::ifstream file(
        engine_path,
        std::ios::binary);

    if(!file)
    {
        std::cout
            << "Failed opening engine"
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

    std::vector<char> buffer(
        size);

    file.read(
        buffer.data(),
        size);

    runtime_ =
        nvinfer1::createInferRuntime(
            gLogger);

    if(!runtime_)
    {
        return false;
    }

    engine_ =
        runtime_->deserializeCudaEngine(
            buffer.data(),
            size);

    if(!engine_)
    {
        return false;
    }

    context_ =
        engine_->createExecutionContext();

    if(!context_)
    {
        return false;
    }

    initialized_ = true;

    std::cout
        << "Hand landmark engine loaded"
        << std::endl;

    return true;
}
bool HandLandmark::infer()
{
    if(!initialized_)
    {
        return false;
    }

    const int INPUT_SIZE =
        3 * 224 * 224;

    float* input_gpu = nullptr;

cudaMalloc(
    (void**)&input_gpu,
    INPUT_SIZE * sizeof(float));

    std::vector<float> input_cpu(
        INPUT_SIZE);

    for(int i = 0;
        i < INPUT_SIZE;
        i++)
    {
        input_cpu[i] =
            static_cast<float>(rand()) /
            RAND_MAX;
    }

    cudaMemcpy(
        input_gpu,
        input_cpu.data(),
        INPUT_SIZE * sizeof(float),
        cudaMemcpyHostToDevice);

    float output0[63];
    float output1[1];
    float output2[1];
    float output3[63];

    float* output0_gpu = nullptr;
    float* output1_gpu = nullptr;
    float* output2_gpu = nullptr;
    float* output3_gpu = nullptr;

cudaMalloc(
    (void**)&output0_gpu,
    sizeof(output0));

cudaMalloc(
    (void**)&output1_gpu,
    sizeof(output1));

cudaMalloc(
    (void**)&output2_gpu,
    sizeof(output2));

cudaMalloc(
    (void**)&output3_gpu,
    sizeof(output3));

    void* bindings[5];

    bindings[0] = input_gpu;
    bindings[1] = output2_gpu;
    bindings[2] = output1_gpu;
    bindings[3] = output0_gpu;
    bindings[4] = output3_gpu;

    bool ok =
        context_->enqueueV2(
            bindings,
            0,
            nullptr);

    if(ok)
    {
        cudaMemcpy(
            output0,
            output0_gpu,
            sizeof(output0),
            cudaMemcpyDeviceToHost);

        int tip = 8 * 3;

        std::cout
            << "Index fingertip: "
            << output0[tip]
            << " "
            << output0[tip + 1]
            << " "
            << output0[tip + 2]
            << std::endl;

        std::cout
            << "All landmarks"
            << std::endl;

        for(int i = 0; i < 21; i++)
        {
            int idx = i * 3;

            std::cout
                << i
                << " : "
                << output0[idx]
                << " "
                << output0[idx + 1]
                << " "
                << output0[idx + 2]
                << std::endl;
        }
}

    cudaFree(input_gpu);

    cudaFree(output0_gpu);
    cudaFree(output1_gpu);
    cudaFree(output2_gpu);
    cudaFree(output3_gpu);

    return ok;
}
