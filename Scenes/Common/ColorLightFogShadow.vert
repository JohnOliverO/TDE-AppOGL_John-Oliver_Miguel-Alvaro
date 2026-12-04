#version 330 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 texCoord;
layout (location = 3) in vec3 tangent;
layout (location = 4) in vec3 bitangent;

out vec2 TexCoord;
out vec3 Normal;
// NM48 vertex TBN: Assimp tangent frame in world space.
out vec3 Tangent;
out vec3 Bitangent;
out vec3 FragPos;
out vec3 Vertex;
out vec4 FragPosLightSpace;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 lightSpaceMatrix;

void main()
{
    FragPos = vec3(model * vec4(position, 1.0));

    FragPosLightSpace = lightSpaceMatrix * vec4(FragPos, 1.0);

    TexCoord = vec2(texCoord.x, texCoord.y);

    mat3 normalMatrix = mat3(transpose(inverse(model)));
    Normal = normalize(normalMatrix * normal);
    Tangent = normalize(mat3(model) * tangent);
    Bitangent = normalize(mat3(model) * bitangent);

    Vertex = position;

    gl_Position = projection * view * model * vec4(position, 1.0f);
}