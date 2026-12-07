#include "Member1_Core/Model.h"
#include "Member1_Core/Shader.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>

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
    for (const Mesh& mesh : m_meshes) {
        mesh.draw(shader);
    }
}

std::shared_ptr<Model> Model::loadFromFile(const std::string& path)
{
    // TODO (Member 1): Parse .obj / .fbx with Assimp (or custom OBJ+MTL loader),
    // load diffuse textures via loadTextureFromFile(), and build Mesh entries.
    std::cerr << "[Model] loadFromFile stub called for '" << path
              << "' - falling back to placeholder textured cube.\n";
    return createPlaceholderCube({220, 160, 100}, {160, 110, 70});
}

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

GLuint Model::loadTextureFromFile(const std::string& path)
{
    stbi_set_flip_vertically_on_load(1);
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cerr << "[Model] Failed to load texture: " << path << "\n";
        return 0;
    }

    GLenum format = GL_RGB;
    if (channels == 1) format = GL_RED;
    else if (channels == 3) format = GL_RGB;
    else if (channels == 4) format = GL_RGBA;

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(format), width, height, 0, format, GL_UNSIGNED_BYTE, data);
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
