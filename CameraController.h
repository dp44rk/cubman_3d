#pragma once
#include <glm/glm.hpp>

struct CameraState {
    glm::vec3 pos{ 2.2f, 1.8f, 2.4f };
    glm::vec3 target{ 0.0f, 0.4f, 0.0f };
    glm::vec3 up{ 0.0f, 1.0f, 0.0f };
    bool ortho = false;
    float orthoSize = 3.0f;
    float fovDeg = 60.0f;
};

class CameraController {
public:
    // 화면 사이즈 (투영행렬에 필요)
    void setViewport(int w, int h);

    // 매 프레임 갱신 (dt: 초)
    void update(float dt);

    // 프리셋 전환 (키 1/2/3에 매핑)
    void preset1(); // 3/4 시점(기본)
    void preset2(); // 오른쪽 측면
    void preset3(); // 정면 정사영(모델링 체크용)

    // 즉시 전환/부드러운 전환 선택
    void setSmooth(bool v) { smooth = v; }
    void setBlendSeconds(float s) { blendSec = s; }

    // 줌(in/out): +는 당기기, -는 밀기
    void zoom(float delta);

    // 뷰/프로젝션/VP 행렬 얻기
    glm::mat4 view() const;
    glm::mat4 proj() const;
    glm::mat4 vp() const;

    // 내부 상태 노출(필요 시)
    const CameraState& state() const { return cur; }

private:
    int width = 800, height = 600;
    bool smooth = true;
    float blendSec = 0.35f;  // 프리셋 전환 블렌딩 시간

    CameraState cur;   // 현재
    CameraState src;   // 블렌딩 시작점
    CameraState dst;   // 목표
    float t = 1.0f;    // 블렌딩 진행(0..1)

    static glm::vec3 lerp(const glm::vec3& a, const glm::vec3& b, float u);
    static float     lerpf(float a, float b, float u);
};
