#include "DeepStreamPipeline.hpp"

#include <iostream>

DeepStreamPipeline::DeepStreamPipeline()
    :
    pipeline_(nullptr)
{
}

DeepStreamPipeline::~DeepStreamPipeline()
{
    if(pipeline_)
    {
        gst_element_set_state(
            pipeline_,
            GST_STATE_NULL);

        gst_object_unref(
            pipeline_);
    }
}

bool DeepStreamPipeline::initialize()
{
    gst_init(nullptr, nullptr);

    std::cout
        << "GStreamer initialized\n";

    return true;
}

bool DeepStreamPipeline::run()
{
    const char* pipeline_str =
        "rtspsrc location=rtsp://admin:Admin%40123@192.168.1.253:554/ latency=100 ! "
        "decodebin ! "
        "fakesink";

    GError* error = nullptr;

    pipeline_ =
        gst_parse_launch(
            pipeline_str,
            &error);

    if(error)
    {
        std::cerr
            << "Parse error: "
            << error->message
            << std::endl;

        g_error_free(error);

        return false;
    }

    if(!pipeline_)
    {
        std::cerr
            << "Pipeline creation failed\n";

        return false;
    }

    GstStateChangeReturn ret =
        gst_element_set_state(
            pipeline_,
            GST_STATE_PLAYING);

    std::cout
        << "State change return: "
        << ret
        << std::endl;

    GstBus* bus =
        gst_element_get_bus(
            pipeline_);

    GstMessage* msg =
        gst_bus_timed_pop_filtered(
            bus,
            10 * GST_SECOND,
            (GstMessageType)(
                GST_MESSAGE_ERROR |
                GST_MESSAGE_EOS));

    if(msg)
    {
        GError* err;
        gchar* debug;

        gst_message_parse_error(
            msg,
            &err,
            &debug);

        std::cerr
            << "GStreamer Error: "
            << err->message
            << std::endl;

        g_error_free(err);
        g_free(debug);

        gst_message_unref(msg);
    }
    else
    {
        std::cout
            << "Pipeline ran for 10 seconds."
            << std::endl;
    }

    gst_object_unref(bus);

    return true;
}
