#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>
#include <vector>

class Shader;
class Cube;

/**
 * 계층 모델의 기본 단위 노드
 * M_local = T(offset) * T(pivot) * RzRyRx(rotXYZ) * T(-pivot) * S(size)
 * M_world = M_parent * M_local
 */
class Node {
public:
    std::string name;

    // 로컬 파라미터
    glm::vec3 offset{ 0.0f };   // 부모 기준 기준위치
    glm::vec3 pivot{ 0.0f };    // 관절 회전 기준(부모 좌표계)
    glm::vec3 rotXYZ{ 0.0f };   // radians (x,y,z) 회전
    glm::vec3 size{ 1.0f };     // 큐브 스케일

    // 렌더링 온/오프(파츠 숨김 용)
    bool visible{ true };

    // 계층
    Node* parent{ nullptr };
    std::vector<Node*> children;

public:
    Node() = default;
    explicit Node(const std::string& n) : name(n) {}
    ~Node();

    // 소유권 단순화: new 한 포인터를 받아 children에 저장(파괴 시 재귀 삭제)
    Node* addChild(Node* child);

    // 편의 설정자
    Node& setOffset(const glm::vec3& v);
    Node& setPivot(const glm::vec3& v);
    Node& setRotXYZ(const glm::vec3& radXYZ);
    Node& setSize(const glm::vec3& v);

    // 행렬
    glm::mat4 localMatrix() const;
    glm::mat4 worldMatrix(const glm::mat4& parentWorld) const;

    // 재귀 렌더링
    void drawRecursive(const glm::mat4& parentWorld,
        const glm::mat4& VP,
        Shader& shader,
        Cube& cube) const;

    // 트리 파괴(재귀)
    void destroyRecursive();
};
