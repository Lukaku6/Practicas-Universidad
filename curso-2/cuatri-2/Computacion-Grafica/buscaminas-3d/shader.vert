#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in vec2 aTexCoord;

out vec3 ourColor;
out vec2 TexCoord;
out vec3 FragPos;
out vec3 Normal;

uniform mat4 Mmodel;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec4 worldPos = Mmodel * vec4(aPos, 1.0);
    FragPos = worldPos.xyz;
    Normal = normalize(mat3(transpose(inverse(Mmodel))) * aNormal);

    gl_Position = projection * view * worldPos;
    ourColor = aColor;
    TexCoord = aTexCoord;
}
