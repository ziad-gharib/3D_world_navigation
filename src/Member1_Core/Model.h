#pragma once

#include "Member1_Core/Mesh.h"
#ifdef WORLDNAV_HAS_ASSIMP
#include <assimp/scene.h>
#endif
#include <glad/glad.h>
#include <array>
#include <memory>
#include <string>
#include <vector>

class Shader;

class Model {
public:
    Model() = default;
    ~Model();
    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    void draw(const Shader& shader) const;
    bool hasTransparentMeshes() const;
    void drawTransparent(const Shader& shader, const glm::mat4& modelMatrix,
        const glm::vec3& cameraPosition) const;

    // TODO (Member 1): Implement Assimp / OBJ+MTL loading from external files.
    static std::shared_ptr<Model> loadFromFile(const std::string& path);

    static std::shared_ptr<Model> createPlaceholderCube(
        const std::array<unsigned char, 3>& colorA = {210, 210, 210},
        const std::array<unsigned char, 3>& colorB = {140, 140, 160});

    static std::shared_ptr<Model> createGroundPlane(
        float size,
        float tileRepeat,
        const std::array<unsigned char, 3>& colorA = {90, 95, 105},
        const std::array<unsigned char, 3>& colorB = {65, 70, 80});

    static GLuint loadTextureFromFile(const std::string& path);
    static std::shared_ptr<Model> createTexturedGroundPlane(float size, float tileRepeat, const std::string& texturePath);
    static GLuint createCheckerboardTexture(
        const std::array<unsigned char, 3>& colorA,
        const std::array<unsigned char, 3>& colorB,
        int gridSize = 8);

private:
    std::vector<Mesh> m_meshes;
    std::vector<GLuint> m_ownedTextures;
    #ifdef WORLDNAV_HAS_ASSIMP
    void processNode(aiNode* node, const aiScene* scene,const aiMatrix4x4& parentTransform, GLuint texture);

    void processMesh(aiMesh* mesh, const aiMatrix4x4& transform, GLuint texture);
#endif
    std::vector<GLuint> m_materialTextures;
    std::vector<float> m_materialOpacities;
    std::vector<glm::vec3> m_materialEmissions;
};
