#pragma once

#include <gst/gst.h>

class Pipeline
{
public:

    Pipeline();

    ~Pipeline();

    bool initialize();

    bool run();

private:

    GstElement* pipeline_;

    GstElement* streammux_;

    GstElement* pgie_;

    GstElement* tiler_;

    GstElement* nvvidconv_;

    GstElement* transform_;

    GstElement* sink_;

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
};
