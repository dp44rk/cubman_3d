#include "Pose.h"
#include <algorithm>

Pose& Pose::setRot(const std::string& name, const glm::vec3& r) {
    rot[name] = r;
    return *this;
}

bool Pose::getRot(const std::string& name, glm::vec3& out) const {
    auto it = rot.find(name);
    if (it == rot.end()) return false;
    out = it->second;
    return true;
}

bool Pose::hasRot(const std::string& name) const {
    return rot.find(name) != rot.end();
}

std::vector<std::string> Pose::channels() const {
    std::vector<std::string> v;
    v.reserve(rot.size());
    for (auto& kv : rot) v.push_back(kv.first);
    return v;
}

// 편의용 선형 보간(없는 채널은 0으로)
Pose Pose::lerp(const Pose& A, const Pose& B, float t) {
    Pose out;
    // 채널 합집합
    for (auto& kv : A.rot) out.rot[kv.first] = kv.second * (1.0f - t);
    for (auto& kv : B.rot) out.rot[kv.first] += kv.second * t; // 없는 채널은 0에서 t*B
    return out;
}
