#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec3 vColor;
out vec3 vNormal;
out vec3 vFragPos;
out vec2 vTexCoord;

uniform mat4 transform;
uniform vec3 uColor;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec4 worldPos = transform * vec4(aPos, 1.0);
    vFragPos = vec3(worldPos);

    mat3 normalMatrix = mat3(transpose(inverse(transform)));
    vNormal = normalize(normalMatrix * aNormal);

    vColor = uColor;
    vTexCoord = aTexCoord;

    gl_Position = projection * view * worldPos;
}