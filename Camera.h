#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    // 상태
    glm::vec3 pos{ 2.2f, 1.8f, 2.6f };
    glm::vec3 target{ 0.0f, 0.6f, 0.0f };
    glm::vec3 up{ 0.0f, 1.0f, 0.0f };

    // 투영
    bool  ortho = false;
    float fovDeg = 60.0f;   // perspective
    float orthoSize = 3.0f; // orthographic half-height

    // 뷰포트
    int width = 800, height = 600;

    // 설정
    void setViewport(int w, int h) { width = w; height = h; }
    void lookAt(const glm::vec3& p, const glm::vec3& tgt, const glm::vec3& u = { 0,1,0 }) {
        pos = p; target = tgt; up = u;
    }

    // 행렬
    glm::mat4 view() const;
    glm::mat4 proj() const;
    glm::mat4 vp()   const;

    void move(const glm::vec3& delta) {
        pos += delta;
        target += delta;
    }

};
