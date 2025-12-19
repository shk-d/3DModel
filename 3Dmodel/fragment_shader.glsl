#version 330 core

in vec3 FragPos;
in vec3 Normal;

out vec4 FragColor;

uniform vec3 u_baseColor;
uniform vec3 u_lightColor;
uniform vec3 u_lightDirection;
uniform vec3 u_viewPos;

void main() {
    // ambient
    float ambientStrength = 0.2;
    vec3 ambient = ambientStrength * u_lightColor;

    // diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(-u_lightDirection);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * u_lightColor;

    // specular
    float specularStrength = 0.5;
    vec3 viewDir = normalize(u_viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * u_lightColor;

    vec3 result = (ambient + diffuse + specular) * u_baseColor;
    FragColor = vec4(result, 1.0);
}
