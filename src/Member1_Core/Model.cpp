#include "Member1_Core/Model.h"
#include "Member1_Core/Shader.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

namespace {

struct ObjMaterial {
    glm::vec3 kd{0.85f, 0.85f, 0.85f};
    std::string diffuseMap;
};

struct ObjFaceVertex {
    int v = -1;
    int vt = -1;
    int vn = -1;
};

struct VertexKey {
    int v;
    int vt;
    int vn;
    bool operator==(const VertexKey& o) const { return v == o.v && vt == o.vt && vn == o.vn; }
};

struct VertexKeyHash {
    size_t operator()(const VertexKey& k) const
    {
        size_t h = static_cast<size_t>(k.v) * 73856093u;
        h ^= static_cast<size_t>(k.vt) * 19349663u;
        h ^= static_cast<size_t>(k.vn) * 83492791u;
        return h;
    }
};

std::string trimWhitespace(const std::string& s)
{
    const size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    const size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

int resolveObjIndex(int rawIdx, int count)
{
    if (rawIdx > 0) return rawIdx - 1;
    if (rawIdx < 0) return count + rawIdx;
    return -1;
}

ObjFaceVertex parseFaceToken(const std::string& token, int vCount, int vtCount, int vnCount)
{
    ObjFaceVertex fv;
    const size_t s1 = token.find('/');
    if (s1 == std::string::npos) {
        fv.v = resolveObjIndex(std::atoi(token.c_str()), vCount);
        return fv;
    }
    fv.v = resolveObjIndex(std::atoi(token.substr(0, s1).c_str()), vCount);

    const size_t s2 = token.find('/', s1 + 1);
    if (s2 == std::string::npos) {
        const std::string vtStr = token.substr(s1 + 1);
        if (!vtStr.empty()) {
            fv.vt = resolveObjIndex(std::atoi(vtStr.c_str()), vtCount);
        }
        return fv;
    }

    const std::string vtStr = token.substr(s1 + 1, s2 - s1 - 1);
    if (!vtStr.empty()) {
        fv.vt = resolveObjIndex(std::atoi(vtStr.c_str()), vtCount);
    }
    const std::string vnStr = token.substr(s2 + 1);
    if (!vnStr.empty()) {
        fv.vn = resolveObjIndex(std::atoi(vnStr.c_str()), vnCount);
    }
    return fv;
}

void parseMtlFile(const std::filesystem::path& mtlPath, std::unordered_map<std::string, ObjMaterial>& materials)
{
    std::ifstream in(mtlPath);
    if (!in.is_open()) {
        std::cerr << "[Model] Warning: Could not open MTL file: " << mtlPath.string() << "\n";
        return;
    }

    std::string currentMat;
    std::string line;
    while (std::getline(in, line)) {
        const std::string trimmed = trimWhitespace(line);
        if (trimmed.empty() || trimmed[0] == '#') {
            continue;
        }

        std::istringstream iss(trimmed);
        std::string cmd;
        iss >> cmd;
        if (cmd == "newmtl") {
            std::string rest;
            std::getline(iss, rest);
            currentMat = trimWhitespace(rest);
            if (!currentMat.empty()) {
                materials[currentMat] = ObjMaterial{};
            }
        } else if (cmd == "Kd" && !currentMat.empty()) {
            float r = 0.85f, g = 0.85f, b = 0.85f;
            if (iss >> r >> g >> b) {
                materials[currentMat].kd = {r, g, b};
            }
        } else if (cmd == "map_Kd" && !currentMat.empty()) {
            std::string rest;
            std::getline(iss, rest);
            materials[currentMat].diffuseMap = trimWhitespace(rest);
        }
    }
}

GLuint createSolidColorTexture(const glm::vec3& rgb)
{
    const unsigned char pixel[3] = {
        static_cast<unsigned char>(std::clamp(rgb.r, 0.0f, 1.0f) * 255.0f),
        static_cast<unsigned char>(std::clamp(rgb.g, 0.0f, 1.0f) * 255.0f),
        static_cast<unsigned char>(std::clamp(rgb.b, 0.0f, 1.0f) * 255.0f)
    };

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, pixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    return textureId;
}

} // namespace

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
    const std::filesystem::path objPath(path);
    std::ifstream in(objPath);
    if (!in.is_open()) {
        std::cerr << "[Model] Failed to open OBJ '" << path
                  << "' - falling back to placeholder textured cube.\n";
        return createPlaceholderCube({220, 160, 100}, {160, 110, 70});
    }

    const std::filesystem::path baseDir = objPath.parent_path();

    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> texCoords;
    std::vector<glm::vec3> normals;
    std::unordered_map<std::string, ObjMaterial> materials;

    struct SubmeshBucket {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::unordered_map<VertexKey, unsigned int, VertexKeyHash> dedup;
    };

    std::unordered_map<std::string, SubmeshBucket> buckets;
    std::vector<std::string> bucketOrder;
    std::string activeMaterial = "__default__";

    auto getBucket = [&](const std::string& matName) -> SubmeshBucket& {
        auto it = buckets.find(matName);
        if (it == buckets.end()) {
            bucketOrder.push_back(matName);
            it = buckets.emplace(matName, SubmeshBucket{}).first;
        }
        return it->second;
    };

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        if (cmd.empty()) {
            continue;
        }

        if (cmd == "v") {
            glm::vec3 p(0.0f);
            if (iss >> p.x >> p.y >> p.z) {
                positions.push_back(p);
            }
        } else if (cmd == "vt") {
            glm::vec2 uv(0.0f);
            if (iss >> uv.x >> uv.y) {
                texCoords.push_back(uv);
            }
        } else if (cmd == "vn") {
            glm::vec3 n(0.0f, 1.0f, 0.0f);
            if (iss >> n.x >> n.y >> n.z) {
                normals.push_back(n);
            }
        } else if (cmd == "mtllib") {
            std::string rest;
            std::getline(iss, rest);
            const std::string mtlFile = trimWhitespace(rest);
            if (!mtlFile.empty()) {
                parseMtlFile(baseDir / mtlFile, materials);
            }
        } else if (cmd == "usemtl") {
            std::string rest;
            std::getline(iss, rest);
            const std::string matName = trimWhitespace(rest);
            activeMaterial = matName.empty() ? "__default__" : matName;
        } else if (cmd == "f") {
            std::vector<ObjFaceVertex> faceVerts;
            std::string token;
            while (iss >> token) {
                const ObjFaceVertex fv = parseFaceToken(
                    token,
                    static_cast<int>(positions.size()),
                    static_cast<int>(texCoords.size()),
                    static_cast<int>(normals.size()));
                if (fv.v >= 0 && fv.v < static_cast<int>(positions.size())) {
                    faceVerts.push_back(fv);
                }
            }
            if (faceVerts.size() < 3) {
                continue;
            }

            SubmeshBucket& bucket = getBucket(activeMaterial);

            // Fan-triangulate triangles, quads, and convex polygons
            for (size_t i = 1; i + 1 < faceVerts.size(); ++i) {
                const std::array<ObjFaceVertex, 3> tri = {faceVerts[0], faceVerts[i], faceVerts[i + 1]};

                // Compute fallback flat normal if any vertex is missing vn
                glm::vec3 flatNormal(0.0f, 1.0f, 0.0f);
                const bool needsFlatNormal = (tri[0].vn < 0 || tri[1].vn < 0 || tri[2].vn < 0);
                if (needsFlatNormal) {
                    const glm::vec3 e1 = positions[static_cast<size_t>(tri[1].v)] - positions[static_cast<size_t>(tri[0].v)];
                    const glm::vec3 e2 = positions[static_cast<size_t>(tri[2].v)] - positions[static_cast<size_t>(tri[0].v)];
                    const glm::vec3 c = glm::cross(e1, e2);
                    const float len = glm::length(c);
                    if (len > 1e-6f) {
                        flatNormal = c / len;
                    }
                }

                for (const ObjFaceVertex& fv : tri) {
                    if (!needsFlatNormal) {
                        const VertexKey key{fv.v, fv.vt, fv.vn};
                        auto it = bucket.dedup.find(key);
                        if (it != bucket.dedup.end()) {
                            bucket.indices.push_back(it->second);
                            continue;
                        }
                        Vertex vert;
                        vert.position = positions[static_cast<size_t>(fv.v)];
                        vert.normal = (fv.vn >= 0 && fv.vn < static_cast<int>(normals.size()))
                            ? normals[static_cast<size_t>(fv.vn)]
                            : flatNormal;
                        vert.texCoord = (fv.vt >= 0 && fv.vt < static_cast<int>(texCoords.size()))
                            ? texCoords[static_cast<size_t>(fv.vt)]
                            : glm::vec2(0.0f);
                        const unsigned int newIdx = static_cast<unsigned int>(bucket.vertices.size());
                        bucket.vertices.push_back(vert);
                        bucket.dedup.emplace(key, newIdx);
                        bucket.indices.push_back(newIdx);
                    } else {
                        Vertex vert;
                        vert.position = positions[static_cast<size_t>(fv.v)];
                        vert.normal = flatNormal;
                        vert.texCoord = (fv.vt >= 0 && fv.vt < static_cast<int>(texCoords.size()))
                            ? texCoords[static_cast<size_t>(fv.vt)]
                            : glm::vec2(0.0f);
                        const unsigned int newIdx = static_cast<unsigned int>(bucket.vertices.size());
                        bucket.vertices.push_back(vert);
                        bucket.indices.push_back(newIdx);
                    }
                }
            }
        }
    }

    if (bucketOrder.empty()) {
        std::cerr << "[Model] OBJ '" << path << "' contained no renderable faces - falling back to placeholder cube.\n";
        return createPlaceholderCube({220, 160, 100}, {160, 110, 70});
    }

    auto model = std::make_shared<Model>();
    std::unordered_map<std::string, GLuint> loadedTextures;

    for (const std::string& matName : bucketOrder) {
        SubmeshBucket& bucket = buckets[matName];
        if (bucket.indices.empty()) {
            continue;
        }

        GLuint texId = 0;
        const auto matIt = materials.find(matName);
        if (matIt != materials.end() && !matIt->second.diffuseMap.empty()) {
            const std::filesystem::path texPath = baseDir / matIt->second.diffuseMap;
            const std::string texKey = texPath.lexically_normal().string();
            auto cacheIt = loadedTextures.find(texKey);
            if (cacheIt != loadedTextures.end()) {
                texId = cacheIt->second;
            } else {
                texId = loadTextureFromFile(texKey);
                if (texId != 0) {
                    loadedTextures.emplace(texKey, texId);
                    model->m_ownedTextures.push_back(texId);
                }
            }
        }

        if (texId == 0) {
            const glm::vec3 kd = (matIt != materials.end()) ? matIt->second.kd : glm::vec3(0.85f);
            texId = createSolidColorTexture(kd);
            model->m_ownedTextures.push_back(texId);
        }

        model->m_meshes.emplace_back(std::move(bucket.vertices), std::move(bucket.indices), texId);
    }

    std::cout << "[Model] Loaded '" << path << "' ("
              << model->m_meshes.size() << " submesh(es), "
              << positions.size() << " verts)\n";
    return model;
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
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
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
