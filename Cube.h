#pragma once
#include <glad/glad.h>

class Cube {
public:
    Cube() = default;
    ~Cube() { destroy(); }

    // 유닛 큐브 생성 (한 변 길이 1, 중심 (0,0,0))
    bool create();
    void draw() const;   // glDrawElements
    void destroy();

private:
    GLuint vao = 0, vbo = 0, ebo = 0;
};
