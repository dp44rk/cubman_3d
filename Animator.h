#pragma once
#include <vector>
#include <string>
#include <unordered_map>

#include "Keyframe.h"
#include "Pose.h"

// 외부에 이미 존재(네 프로젝트에 있는 함수/유틸)
using RigMap = std::unordered_map<std::string, class Node*>;
void applyPoseToRig(const Pose& p, const RigMap& rig);

class Animator {
public:
    // public 상태
    std::vector<Keyframe> keys;
    float duration = 0.0f;  // 애니 전체 길이(초)
    float time = 0.0f;  // 현재 시간
    float speed = 1.0f;  // 재생속도(음수면 역재생)
    bool  playing = true;

    // 선택: 보간 채널 목록 캐시(없어도 동작)
    std::vector<std::string> rotChannels;

    // 제어
    void play() { playing = true; }
    void pause() { playing = false; }
    void stop() { playing = false; time = 0.0f; }

    // 매 프레임
    void update(float dt);

    // 현재 포즈(보간 결과)
    Pose currentPose() const;

    // 리그에 적용
    void apply(const RigMap& rig) const;

    // 키/채널 유틸
    void sortKeys();                // 시간 오름차순 정렬
    void rebuildChannelsFromKeys(); // 키에 등장하는 채널 합집합으로 rotChannels 구성
};
