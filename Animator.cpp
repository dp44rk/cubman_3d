#include "Animator.h"
#include "Interpolator.h"
#include <algorithm>
#include <cmath>
#include <unordered_set>

void applyPoseToRig(const Pose& p, const RigMap& rig);

void Animator::sortKeys() {
    std::sort(keys.begin(), keys.end());
}

void Animator::update(float dt) {
    if (!playing || keys.empty() || duration <= 0.0f) return;
    time += dt * speed;
    // 루프 래핑
    time = Interpolator::wrapTime(time, duration);
}

Pose Animator::currentPose() const {
    if (keys.empty()) return Pose{};
    if (keys.size() == 1 || duration <= 0.0f) return keys.front().pose;

    int i0 = 0, i1 = 0; float alpha = 0.0f;
    Interpolator::findBracketing(keys, time, duration, i0, i1, alpha);

    const Pose& A = keys[i0].pose;
    const Pose& B = keys[i1].pose;

    // 채널 캐시가 있으면 사용, 없으면 합집합 자동 생성
    if (!rotChannels.empty()) {
        return Interpolator::blendPose(A, B, alpha, rotChannels);
    }
    else {
        return Interpolator::blendPose(A, B, alpha);
    }
}

void Animator::apply(const RigMap& rig) const {
    applyPoseToRig(currentPose(), rig);
}

void Animator::rebuildChannelsFromKeys() {
    std::unordered_set<std::string> chset;   // ← set → chset
    for (auto& k : keys) {
        for (auto& kv : k.pose.rot) chset.insert(kv.first);
    }
    rotChannels.assign(chset.begin(), chset.end());
}


#include "Node.h"
#include <unordered_map>
#include <string>

void applyPoseToRig(const Pose& p, const RigMap& rig) {
    for (const auto& kv : p.rot) {
        auto it = rig.find(kv.first);
        if (it != rig.end() && it->second) {
            it->second->setRotXYZ(kv.second);
        }
    }
}
