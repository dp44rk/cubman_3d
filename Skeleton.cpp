#include "Skeleton.h"
#include "Cubeman.h"
#include "Node.h"
#include <glm/glm.hpp>

// 유틸
static inline float half(float v) { return v * 0.5f; }

static void collect(Node* n, RigMap& out) {
    if (!n) return;
    out[n->name] = n;
    for (auto* c : n->children) collect(c, out);
}

Skeleton::~Skeleton() { destroy(); }

void Skeleton::destroy() {
    if (root) { delete root; root = nullptr; }
    rig.clear();
}

void Skeleton::rebuildRig() {
    rig.clear();
    collect(root, rig);
}

void Skeleton::draw(const glm::mat4& VP, Shader& shader, Cube& cube) const {
    if (!root) return;
    root->drawRecursive(glm::mat4(1.0f), VP, shader, cube);
}

/**
 * 큐브맨 구성
 * - 모든 파츠는 유닛 큐브 메시 1개를 변환해 사용 (scale로 비율 조정)
 * - 회전축은 상완/전완/허벅지/종아리의 '윗변 중심'에 두어 관절처럼 동작
 * - 모든 offset은 '부모 좌표계' 기준
 */
void Skeleton::buildCubeman() {
    destroy();
    root = ::buildCubeman();  // ← Cubeman.cpp 전역 함수 호출
    rebuildRig();
}

