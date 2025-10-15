#include "Interpolator.h"
#include <algorithm>
#include <unordered_set>
#include <cmath>

namespace Interpolator {

    glm::vec3 lerpVec3(const glm::vec3& a, const glm::vec3& b, float t) {
        return a + (b - a) * t;
    }
    float wrapTime(float t, float duration) {
        if (duration <= 0.0f) return 0.0f;
        float x = std::fmod(t, duration);
        return (x < 0.0f) ? x + duration : x;
    }

    int findBracketing(const std::vector<Keyframe>& keys, float t, float duration,
        int& i0, int& i1, float& alpha)
    {
        const int n = (int)keys.size();
        if (n == 0) { i0 = i1 = -1; alpha = 0.0f; return -1; }
        if (n == 1 || duration <= 0.0f) { i0 = i1 = 0; alpha = 0.0f; return 0; }

        float tt = wrapTime(t, duration);

        // keys[hi].t > tt 가 되는 최소 hi 탐색
        int hi = 0;
        while (hi < n && keys[hi].t <= tt) ++hi;

        if (hi == 0) {
            // 마지막 ~ 첫 키 구간
            i0 = n - 1; i1 = 0;
            float len = (duration - keys[i0].t) + keys[i1].t;
            float seg = (tt + (duration - keys[i0].t));
            alpha = (len > 1e-6f) ? std::clamp(seg / len, 0.0f, 1.0f) : 0.0f;
            return 0;
        }
        if (hi == n) {
            i0 = n - 1; i1 = 0;
            float len = (duration - keys[i0].t) + keys[i1].t;
            float seg = (tt - keys[i0].t);
            alpha = (len > 1e-6f) ? std::clamp(seg / len, 0.0f, 1.0f) : 0.0f;
            return 0;
        }

        i0 = hi - 1; i1 = hi;
        float t0 = keys[i0].t, t1 = keys[i1].t;
        float len = std::max(1e-6f, t1 - t0);
        alpha = std::clamp((tt - t0) / len, 0.0f, 1.0f);
        return 0;
    }

    Pose blendPose(const Pose& A, const Pose& B, float alpha,
        const std::vector<std::string>& rotChannels)
    {
        Pose out;
        for (const auto& ch : rotChannels) {
            glm::vec3 a(0.0f), b(0.0f);
            A.getRot(ch, a); // 없으면 0 유지
            B.getRot(ch, b);
            out.setRot(ch, lerpVec3(a, b, alpha));
        }
        return out;
    }

    // Interpolator.cpp
    Pose blendPose(const Pose& A, const Pose& B, float alpha)
    {
        std::unordered_set<std::string> chset;
        chset.reserve(A.rot.size() + B.rot.size());
        for (auto& kv : A.rot) chset.insert(kv.first);
        for (auto& kv : B.rot) chset.insert(kv.first);

        Pose out;
        out.rot.reserve(chset.size());
        for (auto& ch : chset) {
            glm::vec3 a(0.0f), b(0.0f);
            A.getRot(ch, a);
            B.getRot(ch, b);
            out.setRot(ch, lerpVec3(a, b, alpha));
        }
        return out;
    }

} // namespace
