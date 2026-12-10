#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;

void main()
{
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    FragPos = worldPos.xyz;
    // Correct for non-uniform model scaling. Normalization is repeated after
    // interpolation in the fragment shader.
    mat3 normalMatrix = transpose(inverse(mat3(uModel)));
    Normal = normalMatrix * aNormal;
    TexCoord = aTexCoord;

    gl_Position = uProjection * uView * worldPos;
}
