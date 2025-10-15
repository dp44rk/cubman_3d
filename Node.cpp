#include "Node.h"
#include "Shader.h"
#include "Cube.h"

Node::~Node() { destroyRecursive(); }

Node* Node::addChild(Node* child) {
    child->parent = this;
    children.push_back(child);
    return child;
}

Node& Node::setOffset(const glm::vec3& v) { offset = v; return *this; }
Node& Node::setPivot(const glm::vec3& v) { pivot = v; return *this; }
Node& Node::setRotXYZ(const glm::vec3& r) { rotXYZ = r; return *this; }
Node& Node::setSize(const glm::vec3& v) { size = v; return *this; }

glm::mat4 Node::localMatrix() const {
    glm::mat4 M(1.0f);
    M = glm::translate(M, offset);
    M = glm::translate(M, pivot);
    M = glm::rotate(M, rotXYZ.z, glm::vec3(0, 0, 1));
    M = glm::rotate(M, rotXYZ.y, glm::vec3(0, 1, 0));
    M = glm::rotate(M, rotXYZ.x, glm::vec3(1, 0, 0));
    M = glm::translate(M, -pivot);
    M = glm::scale(M, size);
    return M;
}

glm::mat4 Node::worldMatrix(const glm::mat4& parentWorld) const {
    return parentWorld * localMatrix();
}

void Node::drawRecursive(const glm::mat4& parentWorld,
    const glm::mat4& VP,
    Shader& shader,
    Cube& cube) const
{
    glm::mat4 M = worldMatrix(parentWorld);
    glm::mat4 MVP = VP * M;

    if (visible) {
        shader.use();
        shader.setMat4("MVP", MVP);
        cube.draw();
    }
    for (auto* c : children) {
        c->drawRecursive(M, VP, shader, cube);
    }
}

void Node::destroyRecursive() {
    for (auto* c : children) { if (c) { c->destroyRecursive(); delete c; } }
    children.clear();
}
