#version 330 core
out vec4 FragColor;

in vec3 Normal;
in vec2 TexCoord;

uniform sampler2D texture1;
uniform bool hasTexture;

void main()
{
    if (hasTexture)
    {
        FragColor = texture(texture1, TexCoord);
    }
    else
    {
        FragColor = vec4(abs(Normal), 1.0);
    }
}