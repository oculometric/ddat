void vertex(in Vertex vert, inout vec4 clip, inout Varyings vars)
{
}

const vec3 light_vec = vec3(-0.6f, 0.2f, -0.8f);

uniform Uniforms
{
    int shading_mode;
    float backface_highlight;
    vec4 shading_colour_a;
    vec4 shading_colour_b;
};
uniform sampler2D backface_image;

float saturate(float f)
{
    return clamp(f, 0.0f, 1.0f);
}

bool fragment(in Varyings vars, out Fragment frag)
{
    bool should_highlight = (backface_highlight == 1.0f && !gl_FrontFacing) || (backface_highlight == 2.0f && gl_FrontFacing);

    if (should_highlight)
    {
        vec2 coord = (gl_FragCoord.xy / vec2(textureSize(backface_image, 0).xy)) * vec2(1.0f, -1.0f);
        coord.y = mod(coord.y, 0.5f);
        if (backface_highlight == 2.0f)
            coord.y += 0.5f;
        frag.colour = texture(backface_image, coord);
    }
    else
    {
        switch (shading_mode)
        {
            case 0:
                float dot_prod = dot(vars.normal.xyz, -light_vec);
                vec3 back_shading = mix(shading_colour_b.rgb, shading_colour_b.rgb * 0.1f, -dot_prod);
                vec3 front_shading = mix(shading_colour_a.rgb, vec3(1.0f, 0.95f, 0.8f), pow(dot_prod, 3.0f));
                frag.colour = vec4(mix(back_shading, front_shading, saturate(dot_prod)), 1.0f); break;
            case 1:
                frag.colour = vec4(vars.position.xyz, 1.0f); break;
            case 2:
                frag.colour = vec4(vars.normal.xyz, 1.0f); break;
        }
    }

    return true;
}
