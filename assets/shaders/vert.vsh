#version 460 core

layout (location = 0) in vec2 vaPosition;
layout (location = 1) in vec2 vaTextureCoordinate;

out vec2 textureCoordinate;

void main() {
	gl_Position = vec4(vaPosition.xy, 0.0, 1.0);
    textureCoordinate = vaTextureCoordinate;
}
