#Vertex Shader
#version 430 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;
out vec3 FragPosView;
out vec3 NormalView;
out vec2 TexCoords;
out vec3 Normal;
uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;
void main()
{
    FragPosView = vec3(View * Model * vec4(aPos, 1.0f));
    gl_Position = Projection * vec4(FragPosView, 1.0f);
    NormalView = mat3(transpose(inverse(View * Model))) * aNormal;
    TexCoords = aTexCoord;
    Normal = aNormal;
}

#Fragment Shader
#version 430 core
struct Material
{
    sampler2D Diffuse;
    sampler2D Specular;
    float Shininess;
};
struct Light
{
    vec3 Direction;
    vec3 Ambient;
    vec3 Diffuse;
    vec3 Specular;
};
struct DirLight
{
    vec3 Direction;
    vec3 Ambient;
    vec3 Diffuse;
    vec3 Specular;
};
struct PointLight
{
    vec3 Position;

    float Constant;
    float Linear;
    float Quadratic;

    vec3 Ambient;
    vec3 Diffuse;
    vec3 Specular;
};
struct SpotLight
{
    float CutOff;
    float OuterCutOff;

    float Constant;
    float Linear;
    float Quadratic;

    vec3 Ambient;
    vec3 Diffuse;
    vec3 Specular;
};
#define NR_POINT_LIGHTS 1
uniform Material material;
uniform DirLight dirLight;
uniform PointLight pointLights[NR_POINT_LIGHTS];
uniform SpotLight spotLight;
uniform mat4 View;
in vec3 FragPosView;
in vec3 NormalView;
in vec2 TexCoords;
in vec3 Normal;
out vec4 fragColor;

vec3 CalculateDirectionalLight(DirLight light, vec3 normal, vec3 viewDir);
vec3 CalculatePointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalculateSpotLight(SpotLight light, vec3 normal, vec3 fragPos,vec3 viewDir);
float LinearizeDepth(float depth);
vec3 SafeguardLight(vec3 Light);
float near = 0.1;
float far = 100.0;
float ambientIntensity = 0.2;

void main()
{
    vec3 norm = normalize(NormalView);
    vec3 viewDir = normalize(-FragPosView);
    vec3 result = vec3(0);
    result += SafeguardLight(CalculateDirectionalLight(dirLight, norm, viewDir));

    for(int i = 0; i < NR_POINT_LIGHTS; i++)
        result += SafeguardLight(CalculatePointLight(pointLights[i], norm, FragPosView, viewDir));

    result += SafeguardLight(CalculateSpotLight(spotLight, norm, FragPosView, viewDir));
    if(result == vec3(0.0)) result = vec3(texture(material.Diffuse, TexCoords));
    fragColor = vec4(result, 1.0);
    // float depth = LinearizeDepth(gl_FragCoord.z) / 10;
    // fragColor = vec4(vec3(depth), 1.0);
}

vec3 CalculateDirectionalLight(DirLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(light.Direction);
    vec3 reflectDir = reflect(lightDir, normal);

    float diff = max(dot(-lightDir, normal), 0.0);
    float spec = pow(max(dot(-viewDir, reflectDir), 0.0), max(material.Shininess, 1.0));

    vec3 ambient  = light.Ambient  * vec3(texture(material.Diffuse , TexCoords));
    vec3 diffuse  = light.Diffuse  * vec3(texture(material.Diffuse , TexCoords)) * diff;
    vec3 specular = light.Specular * vec3(texture(material.Specular, TexCoords)) * spec;

    return ambient + diffuse + specular;
}

vec3 CalculatePointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightPosView = vec3(View * vec4(light.Position, 1.0));
    vec3 lightDir = normalize(fragPos - lightPosView);
    vec3 reflectDir = reflect(lightDir, normal);

    float diff = max(dot(-lightDir, normal) ,0.0);
    float spec = pow(max(dot(-viewDir, reflectDir), 0.0), max(material.Shininess, 1.0));

    float distance = length(fragPos - lightPosView);
    float attenuation = 1.0 / (light.Constant + light.Linear * distance + light.Quadratic * distance * distance);

    vec3 ambiant  = light.Ambient  * vec3(texture(material.Diffuse , TexCoords));
    vec3 diffuse  = light.Diffuse  * vec3(texture(material.Diffuse , TexCoords)) * diff;
    vec3 specular = light.Specular * vec3(texture(material.Specular, TexCoords)) * spec;

    return (ambiant + diffuse + specular) * attenuation;
}

vec3 CalculateSpotLight(SpotLight light, vec3 normal, vec3 fragPos,vec3 viewDir)
{
    vec3 lightDir = normalize(fragPos);

    float diff = max(dot(-lightDir, normal) ,0.0);
    float spec = pow(max(dot( -viewDir, normal), 0.0), max(material.Shininess, 1.0));

    float distance = length(fragPos);
    float attenuation = 1.0 / (light.Constant + light.Linear * distance + light.Quadratic * distance * distance);

    float theta = dot(lightDir, vec3(0.0, 0.0, -1.0));
    float epsilon = light.CutOff - light.OuterCutOff;
    float intensity = clamp((theta - light.OuterCutOff) / epsilon, 0.0, 1.0);

    vec3 ambient  = light.Ambient  * vec3(texture(material.Diffuse, TexCoords));
    vec3 specular = light.Specular * vec3(texture(material.Diffuse, TexCoords)) * spec;
    vec3 diffuse  = light.Diffuse  * vec3(texture(material.Diffuse, TexCoords)) * diff;

    return (ambient + specular + diffuse) * attenuation * intensity;
}

float LinearizeDepth(float depth)
{
    float z = depth * 2.0 - 1.0;
    return (2.0 * near * far) / (far + near - z * (far - near));
}

vec3 SafeguardLight(vec3 Light)
{
    if(any(isnan(Light))) return vec3(0.0);
    return Light;
}
