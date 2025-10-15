#pragma once
#include <vector>
#include <glm/glm.hpp>

/** 공용 메시: VAO/VBO/EBO를 관리하고 draw()만 제공 */
class Mesh {
public:
    Mesh() = default;
    ~Mesh();

    // vertices: float 배열, 기본 레이아웃 = pos(3) + color(3)
    // indices : 그릴 인덱스
    // strideFloats: 한 정점의 float 수(기본 6)
    void create(const std::vector<float>& vertices,
        const std::vector<unsigned int>& indices,
        int strideFloats = 6);

    void draw() const;
    void destroy();

    // 필요하면 외부에서 레이아웃 수정 가능 (기본 pos0(3) + color1(3))
    void setAttributeLayout(int posLocation = 0, int colorLocation = 1);

private:
    unsigned int vao = 0, vbo = 0, ebo = 0;
    int indexCount = 0;
    int stride = 6; // float 단위
    int locPos = 0, locColor = 1;
};
