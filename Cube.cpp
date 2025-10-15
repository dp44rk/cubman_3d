#include "Cube.h"

// pos.xyz (3) + color.rgb (3) = stride 6 floats
// 각 면별 색상 부여(가시성 좋게)
static const float VERTICES[] = {
    //   x     y     z      r    g    b
    // +X face (오른쪽)
     0.5f,-0.5f,-0.5f,   1,0,0,
     0.5f, 0.5f,-0.5f,   1,0,0,
     0.5f, 0.5f, 0.5f,   1,0,0,
     0.5f,-0.5f, 0.5f,   1,0,0,
     // -X face (왼쪽)
     -0.5f,-0.5f, 0.5f,   0,1,0,
     -0.5f, 0.5f, 0.5f,   0,1,0,
     -0.5f, 0.5f,-0.5f,   0,1,0,
     -0.5f,-0.5f,-0.5f,   0,1,0,
     // +Y face (위)
     -0.5f, 0.5f,-0.5f,   0,0,1,
     -0.5f, 0.5f, 0.5f,   0,0,1,
      0.5f, 0.5f, 0.5f,   0,0,1,
      0.5f, 0.5f,-0.5f,   0,0,1,
      // -Y face (아래)
      -0.5f,-0.5f, 0.5f,   1,1,0,
      -0.5f,-0.5f,-0.5f,   1,1,0,
       0.5f,-0.5f,-0.5f,   1,1,0,
       0.5f,-0.5f, 0.5f,   1,1,0,
       // +Z face (앞)
       -0.5f,-0.5f, 0.5f,   1,0,1,
        0.5f,-0.5f, 0.5f,   1,0,1,
        0.5f, 0.5f, 0.5f,   1,0,1,
       -0.5f, 0.5f, 0.5f,   1,0,1,
       // -Z face (뒤)
        0.5f,-0.5f,-0.5f,   0,1,1,
       -0.5f,-0.5f,-0.5f,   0,1,1,
       -0.5f, 0.5f,-0.5f,   0,1,1,
        0.5f, 0.5f,-0.5f,   0,1,1,
};

// 면당 2삼각형 → 36 인덱스
static const unsigned int INDICES[] = {
    // +X
    0,1,2, 0,2,3,
    // -X
    4,5,6, 4,6,7,
    // +Y
    8,9,10, 8,10,11,
    // -Y
    12,13,14, 12,14,15,
    // +Z
    16,17,18, 16,18,19,
    // -Z
    20,21,22, 20,22,23
};

bool Cube::create() {
    if (vao) return true;

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(VERTICES), VERTICES, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(INDICES), INDICES, GL_STATIC_DRAW);

    // aPos = location 0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // aColor = location 1
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
        (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    return true;
}

void Cube::draw() const {
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Cube::destroy() {
    if (ebo) { glDeleteBuffers(1, &ebo); ebo = 0; }
    if (vbo) { glDeleteBuffers(1, &vbo); vbo = 0; }
    if (vao) { glDeleteVertexArrays(1, &vao); vao = 0; }
}
