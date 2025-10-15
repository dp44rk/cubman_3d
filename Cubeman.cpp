#include "Cubeman.h"
#include "Node.h"
#include <glm/glm.hpp>

static inline float half(float v) { return v * 0.5f; }

// joint 아래에 "스케일만 가진" mesh 노드를 붙임
static Node* attachMesh(Node* joint, const std::string& name,
    const glm::vec3& size, const glm::vec3& unitOffset /*±0.5 사용*/) {
    auto* mesh = joint->addChild(new Node(name));
    mesh->setSize(size)
        .setOffset(unitOffset)   // ★ 유닛 기준 오프셋 (±0.5)
        .setPivot({ 0,0,0 });
    return mesh;
}

Node* buildCubeman() {
    // ===== 파라미터 =====
    const float THICK_ARM = 0.22f;
    const float LEN_ARM = 0.62f;
    const float LEN_FORE = 0.62f;

    const float THICK_LEG = 0.26f;
    const float LEN_THIGH = 0.68f;
    const float LEN_SHIN = 0.68f;

    const glm::vec3 BODY_SIZE = { 0.85f, 1.05f, 0.55f };
    const glm::vec3 HEAD_SIZE = { 0.70f, 0.50f, 0.50f };

    const float GAP_SHOULDER = 0.015f;
    const float GAP_NECK = 0.05f;
    const float HIP_SPREAD_X = 0.25f;
    const float SHOULDER_Y = +0.12f;
    const float LEG_Z_BIAS = 0.05f; // 양수면 화면 바깥(+z)로 약간 밀기

    const glm::vec3 UARM_SIZE = { THICK_ARM, LEN_ARM,   THICK_ARM };
    const glm::vec3 FORE_SIZE = { THICK_ARM, LEN_FORE,  THICK_ARM };
    const glm::vec3 THIGH_SIZE = { THICK_LEG, LEN_THIGH, THICK_LEG };
    const glm::vec3 SHIN_SIZE = { THICK_LEG, LEN_SHIN,  THICK_LEG };

    // ===== Body joint (스케일 없음, 렌더 꺼짐) =====
    auto* bodyJ = new Node("Body");
    bodyJ->setSize({ 1,1,1 });
    bodyJ->visible = false;                 // ★ joint는 그리지 않음
    attachMesh(bodyJ, "Body_M", BODY_SIZE, { 0.0f, 0.0f, 0.0f }); // 몸통은 중심 정렬

    // ===== Head =====
    auto* headJ = bodyJ->addChild(new Node("Head"));
    headJ->setSize({ 1,1,1 })
        .setOffset({ 0.0f, half(BODY_SIZE.y) + GAP_NECK, 0.0f })
        .setPivot({ 0,0,0 });
    headJ->visible = false;                 // ★ joint 미표시
    attachMesh(headJ, "Head_M", HEAD_SIZE, { 0.0f, +0.5f, 0.0f }); // 목 위로 반 유닛

    // ===== Arms =====
    const float shoulderX = half(BODY_SIZE.x) + half(UARM_SIZE.x) + GAP_SHOULDER;

    // R Upper Arm joint
    auto* rArmJ = bodyJ->addChild(new Node("R_Arm"));
    rArmJ->setSize({ 1,1,1 }).setOffset({ +shoulderX, SHOULDER_Y, 0.0f });
    rArmJ->visible = false;
    // 상완 메시: 어깨 밑으로 반 유닛
    attachMesh(rArmJ, "R_Arm_M", UARM_SIZE, { 0.0f, -0.5f, 0.0f });

    // R Forearm joint: 상완 실제 길이만큼 아래
    auto* rForeJ = rArmJ->addChild(new Node("R_Forearm"));
    rForeJ->setSize({ 1,1,1 }).setOffset({ 0.0f, -LEN_ARM, 0.0f });
    rForeJ->visible = false;
    // 전완 메시: 팔꿈치에서 반 유닛 아래
    attachMesh(rForeJ, "R_Forearm_M", FORE_SIZE, { 0.0f, -0.5f, 0.0f });

    // L Upper Arm joint
    auto* lArmJ = bodyJ->addChild(new Node("L_Arm"));
    lArmJ->setSize({ 1,1,1 }).setOffset({ -shoulderX, SHOULDER_Y, 0.0f });
    lArmJ->visible = false;
    attachMesh(lArmJ, "L_Arm_M", UARM_SIZE, { 0.0f, -0.5f, 0.0f });

    auto* lForeJ = lArmJ->addChild(new Node("L_Forearm"));
    lForeJ->setSize({ 1,1,1 }).setOffset({ 0.0f, -LEN_ARM, 0.0f });
    lForeJ->visible = false;
    attachMesh(lForeJ, "L_Forearm_M", FORE_SIZE, { 0.0f, -0.5f, 0.0f });

    // ===== Legs =====
    const float hipY = -half(BODY_SIZE.y);

    auto* rThighJ = bodyJ->addChild(new Node("R_UpperLeg"));
    rThighJ->setSize({ 1,1,1 }).setOffset({ +HIP_SPREAD_X, hipY, 0.0f });
    rThighJ->visible = false;
    attachMesh(rThighJ, "R_UpperLeg_M", THIGH_SIZE, { 0.0f, -0.5f, 0.0f });

    auto* rShinJ = rThighJ->addChild(new Node("R_LowerLeg"));
    rShinJ->setSize({ 1,1,1 }).setOffset({ 0.0f, -LEN_THIGH, -LEG_Z_BIAS });
    rShinJ->visible = false;
    attachMesh(rShinJ, "R_LowerLeg_M", SHIN_SIZE, { 0.0f, -0.5f, 0.0f });

    auto* lThighJ = bodyJ->addChild(new Node("L_UpperLeg"));
    lThighJ->setSize({ 1,1,1 }).setOffset({ -HIP_SPREAD_X, hipY, 0.0f });
    lThighJ->visible = false;
    attachMesh(lThighJ, "L_UpperLeg_M", THIGH_SIZE, { 0.0f, -0.5f, 0.0f });

    auto* lShinJ = lThighJ->addChild(new Node("L_LowerLeg"));
    lShinJ->setSize({ 1,1,1 }).setOffset({ 0.0f, -LEN_THIGH, -LEG_Z_BIAS });
    lShinJ->visible = false;
    attachMesh(lShinJ, "L_LowerLeg_M", SHIN_SIZE, { 0.0f, -0.5f, 0.0f });

    return bodyJ;
}
