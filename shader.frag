#version 330 core

struct Material {
    sampler2D texture_diffuse1;
    sampler2D texture_specular1;
    float shininess;
};
struct PointLight {
    vec3 position;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;//衰减的常数项，一次项，二次项
};
#define NR_POINT_LIGHTS 4
uniform PointLight pointlights[NR_POINT_LIGHTS]; //点光源数组


//方向光源
struct DirLight{
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

//聚光灯
struct SpotLight {
    vec3 position;
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;//衰减的常数项，一次项，二次项

    float cutOff; //聚光灯的内角
};


out vec4 FragColor;
in vec3 ourColor;
in vec2 Texcoord;
in vec3 Normal;
in vec3 FragPos;


//材质
uniform Material material;

//光源
uniform DirLight dirlight;
uniform SpotLight spotlight;

//贴图混合值
uniform float mixvalue;

//其他信息
uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 viewPos;

//处理函数
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(-light.direction);
    // 漫反射着色
    float diff = max(dot(normal, lightDir), 0.0);
    // 镜面光着色
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // 合并结果
    vec3 ambient  = light.ambient  * vec3(texture(material.texture_diffuse1, Texcoord));
    vec3 diffuse  = light.diffuse  * diff * vec3(texture(material.texture_diffuse1, Texcoord));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, Texcoord));
    return (ambient + diffuse + specular);
}

//计算点光源
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    // 漫反射着色
    float diff = max(dot(normal, lightDir), 0.0);
    // 镜面光着色
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // 衰减
    float distance    = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + 
                 light.quadratic * (distance * distance));    
    // 合并结果
    vec3 ambient  = light.ambient  * vec3(texture(material.texture_diffuse1, Texcoord));
    vec3 diffuse  = light.diffuse  * diff * vec3(texture(material.texture_diffuse1, Texcoord));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, Texcoord));
    ambient  *= attenuation;
    diffuse  *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir) {
    vec3 lightDir = normalize(light.position - fragPos);
    float theta = dot(lightDir, normalize(-light.direction));
    if (theta > light.cutOff) {
        float diff = max(dot(normal, lightDir), 0.0);
        vec3 reflectDir = reflect(-lightDir, normal);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

        float distance = length(light.position - fragPos);
        float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));

        vec3 ambient  = light.ambient  * vec3(texture(material.texture_diffuse1, Texcoord));
        vec3 diffuse  = light.diffuse  * diff * vec3(texture(material.texture_diffuse1, Texcoord));
        vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, Texcoord));

        ambient  *= attenuation;
        diffuse  *= attenuation;
        specular *= attenuation;

        return ambient + diffuse + specular;
    } else {
        return vec3(0.0);
    }
}

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    vec3 result = vec3(0.0f,0.0f,0.0f); 
    result += CalcDirLight(dirlight, norm, viewDir);
    for(int i=0;i<4;i++){
        result += CalcPointLight(pointlights[i], norm, FragPos, viewDir);
    }
    result += CalcSpotLight(spotlight,norm,FragPos,viewDir);
    FragColor = vec4(result, 1.0);
}
