#version 300 es
precision highp float;

/**
 * \file
 * \author Ginam Park
 * \date 2025 Spring
 * \par CS250 Computer Graphics II
 * \copyright DigiPen Institute of Technology
 */

in vec2 vTextureCoordinates;

layout(location = 0) out vec4 fFragmentColor;

uniform sampler2D uTexture;

void main()
{
    fFragmentColor = texture(uTexture, vTextureCoordinates);
}
