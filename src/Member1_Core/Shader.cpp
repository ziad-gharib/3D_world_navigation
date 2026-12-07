#include "Member1_Core/Shader.h"

#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <iostream>
#include <sstream>

Shader::~Shader()
{
    cleanup();
}

bool Shader::loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath)
{
    std::ifstream vFile(vertexPath);
    std::ifstream fFile(fragmentPath);
    if (!vFile.is_open() || !fFile.is_open()) {
        std::cerr << "[Shader] Failed to open shader files: " << vertexPath << ", " << fragmentPath << "\n";
        return false;
    }

    std::stringstream vStream, fStream;
    vStream << vFile.rdbuf();
    fStream << fFile.rdbuf();
    return loadFromStrings(vStream.str(), fStream.str());
}

bool Shader::loadFromStrings(const std::string& vertexSource, const std::string& fragmentSource)
{
    cleanup();

    const GLuint vert = compileShader(GL_VERTEX_SHADER, vertexSource);
    const GLuint frag = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    if (!vert || !frag) {
        if (vert) glDeleteShader(vert);
        if (frag) glDeleteShader(frag);
        return false;
    }

    m_programId = glCreateProgram();
    glAttachShader(m_programId, vert);
    glAttachShader(m_programId, frag);
    glLinkProgram(m_programId);

    GLint success = 0;
    glGetProgramiv(m_programId, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetProgramInfoLog(m_programId, sizeof(infoLog), nullptr, infoLog);
        std::cerr << "[Shader] Link error:\n" << infoLog << "\n";
        cleanup();
    }

    glDeleteShader(vert);
    glDeleteShader(frag);
    return success != 0;
}

void Shader::use() const
{
    glUseProgram(m_programId);
}

void Shader::cleanup()
{
    if (m_programId != 0) {
        glDeleteProgram(m_programId);
        m_programId = 0;
    }
}

GLuint Shader::compileShader(GLenum type, const std::string& source)
{
    const GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
        std::cerr << "[Shader] Compile error (" << (type == GL_VERTEX_SHADER ? "VERT" : "FRAG")
                  << "):\n" << infoLog << "\n";
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

GLint Shader::uniformLocation(const std::string& name) const
{
    return glGetUniformLocation(m_programId, name.c_str());
}

void Shader::setMat4(const std::string& name, const glm::mat4& mat) const
{
    glUniformMatrix4fv(uniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::setVec3(const std::string& name, const glm::vec3& vec) const
{
    glUniform3fv(uniformLocation(name), 1, glm::value_ptr(vec));
}

void Shader::setVec4(const std::string& name, const glm::vec4& vec) const
{
    glUniform4fv(uniformLocation(name), 1, glm::value_ptr(vec));
}

void Shader::setFloat(const std::string& name, float value) const
{
    glUniform1f(uniformLocation(name), value);
}

void Shader::setInt(const std::string& name, int value) const
{
    glUniform1i(uniformLocation(name), value);
}

void Shader::setBool(const std::string& name, bool value) const
{
    glUniform1i(uniformLocation(name), value ? 1 : 0);
}
