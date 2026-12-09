#include "Member1_Core/Model.h"
#include "Member1_Core/Shader.h"
#ifdef WORLDNAV_HAS_ASSIMP
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#endif
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>
#include <filesystem>

Model::~Model()
{
    for (GLuint texId : m_ownedTextures) {
        if (texId != 0) {
            glDeleteTextures(1, &texId);
        }
    }
    m_ownedTextures.clear();
}

void Model::draw(const Shader& shader) const
{
    for (unsigned int i = 0; i < m_meshes.size(); i++) {
        if (!m_meshes[i].isTransparent()) {
            m_meshes[i].draw(shader);
        }
    }
}

bool Model::hasTransparentMeshes() const
{
    for (unsigned int i = 0; i < m_meshes.size(); i++) {
        if (m_meshes[i].isTransparent()) return true;
    }
    return false;
}

void Model::drawTransparent(const Shader& shader, const glm::mat4& modelMatrix,
    const glm::vec3& cameraPosition) const
{
    std::vector<unsigned int> order;
    for (unsigned int i = 0; i < m_meshes.size(); i++) {
        if (m_meshes[i].isTransparent()) order.push_back(i);
    }
    for (unsigned int i = 0; i < order.size(); i++) {
        for (unsigned int j = i + 1; j < order.size(); j++) {
            glm::vec3 first = glm::vec3(modelMatrix * glm::vec4(m_meshes[order[i]].getCenter(), 1.0f));
            glm::vec3 second = glm::vec3(modelMatrix * glm::vec4(m_meshes[order[j]].getCenter(), 1.0f));
            if (glm::distance(cameraPosition, second) > glm::distance(cameraPosition, first)) {
                unsigned int temporary = order[i];
                order[i] = order[j];
                order[j] = temporary;
            }
        }
    }
    for (unsigned int i = 0; i < order.size(); i++) m_meshes[order[i]].draw(shader);
}

std::shared_ptr<Model> Model::loadFromFile(const std::string& path)
{
#ifdef WORLDNAV_HAS_ASSIMP
    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenNormals);

    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
    {
        std::cerr << "[Model] Failed to load: " << path << "\n";
        std::cerr << importer.GetErrorString() << "\n";
        return nullptr;
    }

    std::cout << "[Model] Meshes found: " << scene->mNumMeshes << "\n";

    std::shared_ptr<Model> model = std::make_shared<Model>();

    GLuint texture = createCheckerboardTexture({255, 255, 255}, {255, 255, 255});
    model->m_ownedTextures.push_back(texture);
        std::filesystem::path modelFile(path);
    std::filesystem::path directory = modelFile.parent_path();

    for (unsigned int i = 0; i < scene->mNumMaterials; i++)
    {
        aiMaterial* material = scene->mMaterials[i];
        GLuint materialTexture = texture;
        aiString textureName;

        if (material->GetTexture(aiTextureType_DIFFUSE, 0, &textureName) == AI_SUCCESS)
        {
            std::filesystem::path textureFile(textureName.C_Str());

            if (textureFile.is_relative())
            {
                textureFile = directory / textureFile;
            }
            if (!std::filesystem::exists(textureFile))
            {
                textureFile = directory.parent_path() / "textures" / textureFile.filename();
            }
            GLuint loadedTexture = loadTextureFromFile(textureFile.string());

            if (loadedTexture != 0)
            {
                materialTexture = loadedTexture;
                model->m_ownedTextures.push_back(loadedTexture);
            }
        }

        model->m_materialTextures.push_back(materialTexture);
        float opacity = 1.0f;
        material->Get(AI_MATKEY_OPACITY, opacity);
        if (opacity < 0.0f) opacity = 0.0f;
        if (opacity > 1.0f) opacity = 1.0f;
        model->m_materialOpacities.push_back(opacity);
        aiColor3D emission(0.0f, 0.0f, 0.0f);
        material->Get(AI_MATKEY_COLOR_EMISSIVE, emission);
        model->m_materialEmissions.push_back(glm::vec3(emission.r, emission.g, emission.b));
    }

    model->processNode(scene->mRootNode, scene, aiMatrix4x4(), texture);

    if (model->m_meshes.empty())
    {
        std::cerr << "[Model] No triangle meshes found: " << path << "\n";
        return nullptr;
    }

    return model;
    #else
    std::cerr << "[Model] Assimp is disabled. Cannot load: " << path << "\n";
    return nullptr;
#endif
}
#ifdef WORLDNAV_HAS_ASSIMP
void Model::processNode(aiNode* node, const aiScene* scene,const aiMatrix4x4& parentTransform, GLuint texture)
{
    aiMatrix4x4 transform = parentTransform * node->mTransformation;

    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        processMesh(mesh, transform, texture);
    }

    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processNode(node->mChildren[i], scene, transform, texture);
    }
}
#endif

#ifdef WORLDNAV_HAS_ASSIMP
void Model::processMesh(aiMesh* mesh, const aiMatrix4x4& transform, GLuint texture)
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    aiMatrix3x3 normalMatrix(transform);
    normalMatrix.Inverse().Transpose();

    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        Vertex vertex;

        aiVector3D position = transform * mesh->mVertices[i];
        vertex.position = glm::vec3(position.x, position.y, position.z);

        vertex.normal = glm::vec3(0.0f, 1.0f, 0.0f);
        if (mesh->HasNormals())
        {
            aiVector3D normal = normalMatrix * mesh->mNormals[i];
            normal.Normalize();
            vertex.normal = glm::vec3(normal.x, normal.y, normal.z);
        }

        vertex.texCoord = glm::vec2(0.0f, 0.0f);
        if (mesh->mTextureCoords[0])
        {
            vertex.texCoord = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
        }

        vertices.push_back(vertex);
    }

    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        const aiFace& face = mesh->mFaces[i];

        if (face.mNumIndices != 3)
        {
            continue;
        }

        for (unsigned int j = 0; j < face.mNumIndices; j++)
        {
            indices.push_back(face.mIndices[j]);
        }
    }

    if (!indices.empty())
    {
        if (mesh->mMaterialIndex < m_materialTextures.size())
        {
            texture = m_materialTextures[mesh->mMaterialIndex];
        }

        float opacity = 1.0f;
        glm::vec3 emission(0.0f);
        if (mesh->mMaterialIndex < m_materialOpacities.size()) {
            opacity = m_materialOpacities[mesh->mMaterialIndex];
            emission = m_materialEmissions[mesh->mMaterialIndex];
        }
        m_meshes.push_back(Mesh(vertices, indices, texture, opacity, emission));
    }
}
#endif

std::shared_ptr<Model> Model::createPlaceholderCube(
    const std::array<unsigned char, 3>& colorA,
    const std::array<unsigned char, 3>& colorB)
{
    auto model = std::make_shared<Model>();
    const GLuint tex = createCheckerboardTexture(colorA, colorB, 4);
    model->m_ownedTextures.push_back(tex);
    model->m_meshes.push_back(Mesh::createUnitCube(tex));
    return model;
}

std::shared_ptr<Model> Model::createGroundPlane(
    float size,
    float tileRepeat,
    const std::array<unsigned char, 3>& colorA,
    const std::array<unsigned char, 3>& colorB)
{
    auto model = std::make_shared<Model>();
    const GLuint tex = createCheckerboardTexture(colorA, colorB, 4);
    model->m_ownedTextures.push_back(tex);
    model->m_meshes.push_back(Mesh::createGroundPlane(size, tileRepeat, tex));
    return model;
}
std::shared_ptr<Model> Model::createTexturedGroundPlane(float size, float tileRepeat, const std::string& texturePath)
{
    std::shared_ptr<Model> model = std::make_shared<Model>();

    GLuint texture = loadTextureFromFile(texturePath);

    if (texture == 0)
    {
        return nullptr;
    }

    model->m_ownedTextures.push_back(texture);
    model->m_meshes.push_back(Mesh::createGroundPlane(size, tileRepeat, texture));

    return model;
}

GLuint Model::loadTextureFromFile(const std::string& path)
{
    stbi_set_flip_vertically_on_load(1);
        int width = 0;
    int height = 0;
    int channels = 0;

    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, STBI_rgb_alpha);

    if (data == nullptr)
    {
        std::cerr << "[Model] Failed to load texture: " << path << "\n";
        return 0;
    }

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
    return textureId;
}


GLuint Model::createCheckerboardTexture(
    const std::array<unsigned char, 3>& colorA,
    const std::array<unsigned char, 3>& colorB,
    int gridSize)
{
    constexpr int texSize = 64;
    const int cellSize = texSize / (gridSize > 0 ? gridSize : 4);
    std::vector<unsigned char> pixels(static_cast<size_t>(texSize * texSize * 3));

    for (int y = 0; y < texSize; ++y) {
        for (int x = 0; x < texSize; ++x) {
            const bool isEven = ((x / cellSize) + (y / cellSize)) % 2 == 0;
            const auto& c = isEven ? colorA : colorB;
            const size_t idx = static_cast<size_t>((y * texSize + x) * 3);
            pixels[idx + 0] = c[0];
            pixels[idx + 1] = c[1];
            pixels[idx + 2] = c[2];
        }
    }

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texSize, texSize, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    return textureId;
}
