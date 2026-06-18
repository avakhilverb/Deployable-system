#pragma once

#include <gst/gst.h>

class DeepStreamPipeline
{
public:

    DeepStreamPipeline();

    ~DeepStreamPipeline();

    bool initialize();

    bool run();

private:

    GstElement* pipeline_;
};

