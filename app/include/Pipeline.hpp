#pragma once

#include "InferenceManager.hpp"
#include "Tracker3D.hpp"
#include "Triangulator.hpp"

#include <gst/gst.h>
#include "HandLandmark.hpp"
#include "PalmDetector.hpp"

class Pipeline
{
public:

    Pipeline();

    ~Pipeline();

    bool initialize();

    bool run();

    friend GstPadProbeReturn
    pgie_src_pad_buffer_probe(
        GstPad*,
        GstPadProbeInfo*,
        gpointer);

private:

    GstElement* pipeline_;

    GstElement* streammux_;

    GstElement* pgie_;

    GstElement* tiler_;

    GstElement* nvvidconv_;

    GstElement* nvosd_;

    GstElement* transform_;

    GstElement* sink_;

    HandLandmark hand_landmark_;

    bool buildPipeline();

    bool addSources();

    static void cb_newpad(
        GstElement* decodebin,
        GstPad* decoder_src_pad,
        gpointer data);

    static void decodebin_child_added(
        GstChildProxy* child_proxy,
        GObject* object,
        gchar* name,
        gpointer user_data);

    GstElement* createSourceBin(
        guint index,
        const gchar* uri);

InferenceManager inference_;

Tracker3D tracker_;

Triangulator triangulator_;

PalmDetector palm_detector_;
};
