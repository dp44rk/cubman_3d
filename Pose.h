#pragma once
#include <glm/glm.hpp>
#include <string>
#include <unordered_map>
#include <vector>

class Pose {
public:
    // 채널 이름(노드 이름) → 회전(오일러 XYZ 라디안)
    std::unordered_map<std::string, glm::vec3> rot;

    // 채널 세팅
    Pose& setRot(const std::string& name, const glm::vec3& r);

    // 채널 조회
    bool getRot(const std::string& name, glm::vec3& out) const; // 없으면 false
    bool hasRot(const std::string& name) const;

    // 유틸
    std::vector<std::string> channels() const;

    // 보간(없으면 0으로 간주) — 편의용 (Interpolator가 완전판으로 있음)
    static Pose lerp(const Pose& A, const Pose& B, float t);
};
