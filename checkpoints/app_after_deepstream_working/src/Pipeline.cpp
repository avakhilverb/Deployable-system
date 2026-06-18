#include "Pipeline.hpp"

#include <gst/gst.h>

#include <cstring>
#include <iostream>

#include "gstnvdsmeta.h"
#include "nvdsmeta.h"

static GstPadProbeReturn
pgie_src_pad_buffer_probe(
    GstPad* pad,
    GstPadProbeInfo* info,
    gpointer user_data)
{
    GstBuffer* buf =
        (GstBuffer*)info->data;

    if(!buf)
    {
        return GST_PAD_PROBE_OK;
    }

    NvDsBatchMeta* batch_meta =
        gst_buffer_get_nvds_batch_meta(
            buf);

    if(!batch_meta)
    {
        return GST_PAD_PROBE_OK;
    }

    for(NvDsMetaList* l_frame =
            batch_meta->frame_meta_list;
        l_frame != NULL;
        l_frame = l_frame->next)
    {
        NvDsFrameMeta* frame_meta =
            (NvDsFrameMeta*)l_frame->data;

        guint object_count = 0;

        for(NvDsMetaList* l_obj =
                frame_meta->obj_meta_list;
            l_obj != NULL;
            l_obj = l_obj->next)
        {
            NvDsObjectMeta* obj_meta =
                (NvDsObjectMeta*)l_obj->data;

            object_count++;
/*
            std::cout
                << "Class "
                << obj_meta->class_id
                << " Confidence "
                << obj_meta->confidence
                << std::endl;
*/
        }

        std::cout
            << "Frame "
            << frame_meta->frame_num
            << " Objects "
            << object_count
            << std::endl;
    }

    return GST_PAD_PROBE_OK;
}

Pipeline::Pipeline()
    :
    pipeline_(nullptr),
    streammux_(nullptr),
    pgie_(nullptr),
    tiler_(nullptr),
    nvvidconv_(nullptr),
    transform_(nullptr),
    sink_(nullptr)
{
}

Pipeline::~Pipeline()
{
    if (pipeline_)
    {
        gst_element_set_state(
            pipeline_,
            GST_STATE_NULL);

        gst_object_unref(
            pipeline_);

        pipeline_ = nullptr;
    }
}

void Pipeline::cb_newpad(
    GstElement*,
    GstPad* decoder_src_pad,
    gpointer data)
{
    GstCaps* caps =
        gst_pad_get_current_caps(
            decoder_src_pad);

    if (!caps)
    {
        return;
    }

    const GstStructure* str =
        gst_caps_get_structure(
            caps,
            0);

    const gchar* name =
        gst_structure_get_name(
            str);

    GstElement* source_bin =
        (GstElement*)data;

    GstCapsFeatures* features =
        gst_caps_get_features(
            caps,
            0);

    if (!strncmp(name, "video", 5))
    {
        if (gst_caps_features_contains(
                features,
                "memory:NVMM"))
        {
            GstPad* ghost_pad =
                gst_element_get_static_pad(
                    source_bin,
                    "src");

            gst_ghost_pad_set_target(
                GST_GHOST_PAD(ghost_pad),
                decoder_src_pad);

            gst_object_unref(
                ghost_pad);
        }
    }

    gst_caps_unref(caps);
}

void Pipeline::decodebin_child_added(
    GstChildProxy*,
    GObject* object,
    gchar* name,
    gpointer user_data)
{
    if (g_strrstr(name, "decodebin") == name)
    {
        g_signal_connect(
            object,
            "child-added",
            G_CALLBACK(
                Pipeline::decodebin_child_added),
            user_data);
    }
}

GstElement* Pipeline::createSourceBin(
    guint index,
    const gchar* uri)
{
    gchar bin_name[32];

    snprintf(
        bin_name,
        sizeof(bin_name),
        "source-bin-%02d",
        index);

    GstElement* bin =
        gst_bin_new(bin_name);

    GstElement* uri_decode_bin =
        gst_element_factory_make(
            "uridecodebin",
            "uri-decode-bin");

    if (!bin || !uri_decode_bin)
    {
        return nullptr;
    }

    g_object_set(
        G_OBJECT(uri_decode_bin),
        "uri",
        uri,
        NULL);

    g_signal_connect(
        uri_decode_bin,
        "pad-added",
        G_CALLBACK(
            Pipeline::cb_newpad),
        bin);

    g_signal_connect(
        uri_decode_bin,
        "child-added",
        G_CALLBACK(
            Pipeline::decodebin_child_added),
        bin);

    gst_bin_add(
        GST_BIN(bin),
        uri_decode_bin);

    gst_element_add_pad(
        bin,
        gst_ghost_pad_new_no_target(
            "src",
            GST_PAD_SRC));

    return bin;
}

bool Pipeline::addSources()
{
    const char* cams[3] =
    {
        "rtsp://admin:Admin%40123@192.168.1.251:554/",
        "rtsp://admin:Admin%40123@192.168.1.252:554/",
        "rtsp://admin:Admin%40123@192.168.1.253:554/"
    };

    for (guint i = 0; i < 3; i++)
    {
        GstElement* source_bin =
            createSourceBin(
                i,
                cams[i]);

        if (!source_bin)
        {
            return false;
        }

        gst_bin_add(
            GST_BIN(pipeline_),
            source_bin);

        gchar pad_name[16];

        snprintf(
            pad_name,
            sizeof(pad_name),
            "sink_%u",
            i);

        GstPad* sinkpad =
            gst_element_get_request_pad(
                streammux_,
                pad_name);

        GstPad* srcpad =
            gst_element_get_static_pad(
                source_bin,
                "src");

        if (!sinkpad || !srcpad)
        {
            return false;
        }

        gst_pad_link(
            srcpad,
            sinkpad);

        gst_object_unref(srcpad);
        gst_object_unref(sinkpad);
    }

    return true;
}

bool Pipeline::buildPipeline()
{
    pipeline_ =
        gst_pipeline_new(
            "deployable-system");

    streammux_ =
        gst_element_factory_make(
            "nvstreammux",
            "streammux");

    pgie_ =
        gst_element_factory_make(
            "nvinfer",
            "primary-infer");

    tiler_ =
        gst_element_factory_make(
            "nvmultistreamtiler",
            "tiler");

    nvvidconv_ =
        gst_element_factory_make(
            "nvvidconv",
            "converter");

    transform_ =
        gst_element_factory_make(
            "nvegltransform",
            "transform");

    sink_ =
        gst_element_factory_make(
            "nveglglessink",
            "sink");

    if (!pipeline_ ||
        !streammux_ ||
        !pgie_ ||
        !tiler_ ||
        !nvvidconv_ ||
        !transform_ ||
        !sink_)
    {
        std::cerr
            << "Failed creating elements"
            << std::endl;

        return false;
    }

GstPad* pgie_src_pad =
    gst_element_get_static_pad(
        pgie_,
        "src");

if(pgie_src_pad)
{
    gst_pad_add_probe(
        pgie_src_pad,
        GST_PAD_PROBE_TYPE_BUFFER,
        pgie_src_pad_buffer_probe,
        nullptr,
        nullptr);

    gst_object_unref(
        pgie_src_pad);
}

    g_object_set(
        G_OBJECT(streammux_),
        "batch-size",
        3,
        NULL);

    g_object_set(
        G_OBJECT(streammux_),
        "width",
        1280,
        NULL);

    g_object_set(
        G_OBJECT(streammux_),
        "height",
        720,
        NULL);

    g_object_set(
        G_OBJECT(streammux_),
        "live-source",
        TRUE,
        NULL);

    g_object_set(
        G_OBJECT(pgie_),
        "config-file-path",
        "/home/jetson/deployable_system/models/configs/pgie_config.txt",
        NULL);

    g_object_set(
        G_OBJECT(tiler_),
        "rows",
        2,
        NULL);

    g_object_set(
        G_OBJECT(tiler_),
        "columns",
        2,
        NULL);

    g_object_set(
        G_OBJECT(tiler_),
        "width",
        1280,
        NULL);

    g_object_set(
        G_OBJECT(tiler_),
        "height",
        720,
        NULL);

    gst_bin_add_many(
        GST_BIN(pipeline_),
        streammux_,
        pgie_,
        tiler_,
        nvvidconv_,
        transform_,
        sink_,
        NULL);

    if (!gst_element_link_many(
            streammux_,
            pgie_,
            tiler_,
            nvvidconv_,
            transform_,
            sink_,
            NULL))
    {
        std::cerr
            << "Pipeline link failed"
            << std::endl;

        return false;
    }

    if (!addSources())
    {
        return false;
    }

    std::cout
        << "Backbone + nvinfer created"
        << std::endl;

    return true;
}

bool Pipeline::initialize()
{
    gst_init(
        nullptr,
        nullptr);

    std::cout
        << "GStreamer initialized"
        << std::endl;

    return buildPipeline();
}

bool Pipeline::run()
{
    std::cout
        << "Starting pipeline..."
        << std::endl;

    GstStateChangeReturn ret =
        gst_element_set_state(
            pipeline_,
            GST_STATE_PLAYING);

    if (ret == GST_STATE_CHANGE_FAILURE)
    {
        std::cerr
            << "Failed to start pipeline"
            << std::endl;

        return false;
    }

    std::cout
        << "Pipeline PLAYING"
        << std::endl;

    GMainLoop* loop =
        g_main_loop_new(
            nullptr,
            FALSE);

    g_main_loop_run(loop);

    g_main_loop_unref(loop);

    return true;
}
