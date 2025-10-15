#pragma once
#include <glm/glm.hpp>
#include <unordered_map>
#include <string>

class Node;
class Shader;
class Cube;

using RigMap = std::unordered_map<std::string, Node*>;

/** 간단한 리그 관리자 */
class Skeleton {
public:
    Node* root = nullptr;   // Body
    RigMap rig;              // 이름→노드 포인터(애니메이션 적용용)

    Skeleton() = default;
    ~Skeleton();

    // 큐브맨 트리 생성 (이미 존재하면 파괴 후 재생성)
    void buildCubeman();

    // VP 행렬로 전체 렌더
    void draw(const glm::mat4& VP, Shader& shader, Cube& cube) const;

    // 리그 맵 재생성(내부 사용)
    void rebuildRig();

    // 파괴
    void destroy();
};
