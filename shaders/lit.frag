#version 330 core

struct DirLight {
    bool enabled;
    vec3 direction;
    vec3 color;
    float intensity;
};

struct PointLight {
    bool enabled;
    vec3 position;
    vec3 color;
    float intensity;
    float constant;
    float linear;
    float quadratic;
};

struct SpotLight {
    bool enabled;
    vec3 position;
    vec3 direction;
    vec3 color;
    float intensity;
    float innerCutoffCos;
    float outerCutoffCos;
    float constant;
    float linear;
    float quadratic;
};

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform sampler2D uDiffuseMap;
uniform vec3 uColorTint;
uniform vec3 uViewPos;
uniform float uOpacity;
uniform vec3 uEmission;
uniform vec3 uAmbientColor;
uniform float uAmbientStrength;

uniform DirLight uDirLight;
uniform PointLight uPointLight;
uniform SpotLight uSpotLight;

out vec4 FragColor;

vec3 calcBlinnPhong(vec3 lightDir, vec3 viewDir, vec3 norm, vec3 albedo, vec3 lightColor, float intensity)
{
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfDir), 0.0), 32.0);

    vec3 ambient  = 0.12 * lightColor * albedo;
    vec3 diffuse  = diff * lightColor * albedo;
    vec3 specular = 0.25 * spec * lightColor;
    return (ambient + diffuse + specular) * intensity;
}

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(uViewPos - FragPos);
    vec4 sampledColor = texture(uDiffuseMap, TexCoord);
    if (sampledColor.a < 0.1) discard;
    vec3 albedo = sampledColor.rgb * uColorTint;

    vec3 result = uAmbientStrength * uAmbientColor * albedo;

    if (uDirLight.enabled) {
        vec3 lightDir = normalize(-uDirLight.direction);
        result += calcBlinnPhong(lightDir, viewDir, norm, albedo, uDirLight.color, uDirLight.intensity);
    }

    if (uPointLight.enabled) {
        vec3 toLight = uPointLight.position - FragPos;
        float dist = length(toLight);
        vec3 lightDir = toLight / max(dist, 0.0001);
        float attenuation = 1.0 / (uPointLight.constant + uPointLight.linear * dist + uPointLight.quadratic * dist * dist);
        result += calcBlinnPhong(lightDir, viewDir, norm, albedo, uPointLight.color, uPointLight.intensity) * attenuation;
    }

    if (uSpotLight.enabled) {
        vec3 toLight = uSpotLight.position - FragPos;
        float dist = length(toLight);
        vec3 lightDir = toLight / max(dist, 0.0001);
        float theta = dot(lightDir, normalize(-uSpotLight.direction));
        float epsilon = max(uSpotLight.innerCutoffCos - uSpotLight.outerCutoffCos, 0.0001);
        float spotFactor = clamp((theta - uSpotLight.outerCutoffCos) / epsilon, 0.0, 1.0);
        float attenuation = 1.0 / (uSpotLight.constant + uSpotLight.linear * dist + uSpotLight.quadratic * dist * dist);
        result += calcBlinnPhong(lightDir, viewDir, norm, albedo, uSpotLight.color, uSpotLight.intensity) * attenuation * spotFactor;
    }

    result += uEmission * albedo;
    FragColor = vec4(result, sampledColor.a * uOpacity);
}
