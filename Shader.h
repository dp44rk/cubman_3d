#pragma once
#include <string>
#include <glm/glm.hpp>

class Shader {
public:
    unsigned int id = 0;

    Shader() = default;
    // 파일 경로로부터 셰이더 생성/링크
    Shader(const char* vertexPath, const char* fragmentPath);

    // 프로그램 바인드
    void use() const;

    // 유니폼 편의 함수들
    void setBool(const std::string& name, bool  value) const;
    void setInt(const std::string& name, int   value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec3(const std::string& name, const glm::vec3& v) const;
    void setMat4(const std::string& name, const glm::mat4& m) const;

    // 수동 해제(선택)
    void destroy();

private:
    static std::string readFile(const char* path);
    static void checkCompileErrors(unsigned int object, const std::string& type);
};
