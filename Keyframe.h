#pragma once
#include "Pose.h"

struct Keyframe {
    float t = 0.0f; // seconds
    Pose  pose;

    Keyframe() = default;
    Keyframe(float time, const Pose& p) : t(time), pose(p) {}

    static Keyframe T(float time, Pose p) { return Keyframe(time, p); }
    bool operator<(const Keyframe& o) const { return t < o.t; }
};
