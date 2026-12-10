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

vec3 calcBlinnPhong(
    vec3 lightDir,
    vec3 viewDir,
    vec3 norm,
    vec3 albedo,
    vec3 lightColor,
    float intensity)
{
    float diffuseFactor = max(dot(norm, lightDir), 0.0);
    vec3 halfVector = lightDir + viewDir;
    float halfLengthSquared = dot(halfVector, halfVector);
    vec3 halfDir = norm;
    if (halfLengthSquared > 0.000001) {
        halfDir = halfVector * inversesqrt(halfLengthSquared);
    }
    float specularFactor = 0.0;
    if (diffuseFactor > 0.0) {
        specularFactor = pow(max(dot(norm, halfDir), 0.0), 40.0);
    }

    vec3 diffuse = diffuseFactor * lightColor * albedo;
    vec3 specular = 0.28 * specularFactor * lightColor;
    return (diffuse + specular) * max(intensity, 0.0);
}

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(uViewPos - FragPos);
    vec4 sampledColor = texture(uDiffuseMap, TexCoord);
    float finalAlpha = sampledColor.a * clamp(uOpacity, 0.0, 1.0);
    if (finalAlpha < 0.05) {
        discard;
    }
    vec3 albedo = max(sampledColor.rgb * uColorTint, vec3(0.0));

    // Ambient is evaluated exactly once. Each explicit light contributes only
    // diffuse and specular energy, preventing the scene from becoming brighter
    // merely because another light is enabled.
    vec3 result = uAmbientStrength * uAmbientColor * albedo;

    if (uDirLight.enabled) {
        vec3 lightDir = normalize(-uDirLight.direction);
        result += calcBlinnPhong(lightDir, viewDir, norm, albedo, uDirLight.color, uDirLight.intensity);
    }

    if (uPointLight.enabled) {
        vec3 toLight = uPointLight.position - FragPos;
        float dist = length(toLight);
        vec3 lightDir = toLight / max(dist, 0.0001);
        float attenuationDenominator = max(
            uPointLight.constant + uPointLight.linear * dist + uPointLight.quadratic * dist * dist,
            0.0001);
        float attenuation = 1.0 / attenuationDenominator;
        result += calcBlinnPhong(lightDir, viewDir, norm, albedo, uPointLight.color, uPointLight.intensity) * attenuation;
    }

    if (uSpotLight.enabled) {
        vec3 toLight = uSpotLight.position - FragPos;
        float dist = length(toLight);
        vec3 lightDir = toLight / max(dist, 0.0001);
        float theta = dot(lightDir, normalize(-uSpotLight.direction));
        float epsilon = max(uSpotLight.innerCutoffCos - uSpotLight.outerCutoffCos, 0.0001);
        float spotFactor = clamp((theta - uSpotLight.outerCutoffCos) / epsilon, 0.0, 1.0);
        float attenuationDenominator = max(
            uSpotLight.constant + uSpotLight.linear * dist + uSpotLight.quadratic * dist * dist,
            0.0001);
        float attenuation = 1.0 / attenuationDenominator;
        result += calcBlinnPhong(lightDir, viewDir, norm, albedo, uSpotLight.color, uSpotLight.intensity) * attenuation * spotFactor;
    }

    // Material emission remains visible when Horror Mode dims scene lighting.
    result += uEmission * albedo;
    FragColor = vec4(max(result, vec3(0.0)), finalAlpha);
}
