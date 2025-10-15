#pragma once
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include "Keyframe.h"

namespace Interpolator {

    glm::vec3 lerpVec3(const glm::vec3& a, const glm::vec3& b, float t);
    float     lerpf(float a, float b, float t);

    float wrapTime(float t, float duration);

    // [t0,t1]을 찾고 보간계수 alpha 산출 (루프 고려)
    // keys는 시간 오름차순 가정, 반환 0=정상, <0=키 없음
    int findBracketing(const std::vector<Keyframe>& keys, float t, float duration,
        int& i0, int& i1, float& alpha);

    // 채널 목록을 명시해서 보간(실제 Pose 값 사용, 없으면 0)
    Pose blendPose(const Pose& A, const Pose& B, float alpha,
        const std::vector<std::string>& rotChannels);

    // 채널 목록 없이 A/B의 합집합으로 보간
    Pose blendPose(const Pose& A, const Pose& B, float alpha);
}
