#version 460 core

out vec3 finalColor;

in vec2 textureCoordinate;

uniform ivec2 FrameResolution;
uniform ivec2 RenderResolution;

layout(binding = 0, std430) buffer RenderBuffer {
    vec4 image[];
} rb;

vec3 LinearToSrgb(vec3 linear) {
	vec3 SRGBLo = linear * 12.92f;
	vec3 SRGBHi = (pow(abs(linear), vec3(1.0f/2.4f)) * 1.055f) - 0.055f;
	vec3 SRGB = mix(SRGBHi, SRGBLo, step(linear, vec3(0.0031308f)));
	return SRGB;
}

void main() {
	vec2 uv = (gl_FragCoord.xy + (1.0 / vec2(FrameResolution))) / vec2(FrameResolution);
	uv = uv * 2.0 - 1.0;
	uv.x *= float(FrameResolution.x) / float(FrameResolution.y);
	uv.x *= float(RenderResolution.y) / float(RenderResolution.x);
	uv = uv * 0.5 + 0.5;
	if (clamp(uv + vec2(0.0, -0.0), 0.0, 1.0) != (uv + vec2(0.0, -0.0))) {
		finalColor = vec3(0.0);
		return;
	}
    ivec2 coord = ivec2(clamp(uv, 0.0, 1.0) * vec2(RenderResolution.x, RenderResolution.y));
	finalColor = 1.0 - exp(-rb.image[coord.x + RenderResolution.x * coord.y].rgb * 7e-2);
}
