#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

class Shader;

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};

class Mesh {
public:
    Mesh() = default;
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, GLuint diffuseTexture,
        float opacity = 1.0f, glm::vec3 emission = glm::vec3(0.0f));
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void draw(const Shader& shader) const;
    bool isTransparent() const { return m_opacity < 0.999f; }
    glm::vec3 getCenter() const { return m_center; }

    static Mesh createUnitCube(GLuint diffuseTexture);
    static Mesh createGroundPlane(float size, float tileRepeat, GLuint diffuseTexture);

private:
    void setupMesh();
    void release();

    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;
    GLuint m_diffuseTexture = 0;
    float m_opacity = 1.0f;
    glm::vec3 m_emission{0.0f};
    glm::vec3 m_center{0.0f};

    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
};
