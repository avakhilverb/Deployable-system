#include "Tracker3D.hpp"

Tracker3D::Tracker3D()
    :
    initialized_(false)
{
}

Tracker3D::~Tracker3D()
{
}

bool Tracker3D::initialize()
{
    initialized_ = true;

    return true;
}

Track Tracker3D::update(
    uint64_t id,
    float x,
    float y)
{
    auto it =
        tracks_.find(id);

    if(it == tracks_.end())
    {
        Track track;

        track.id = id;
        track.x = x;
        track.y = y;
        track.age = 1;

        tracks_[id] = track;

        return track;
    }

    it->second.x = x;
    it->second.y = y;
    it->second.age++;

    return it->second;
}
