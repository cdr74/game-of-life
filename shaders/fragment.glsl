#version 330 core
in vec2 TexCoord;
out vec4 FragColor;
uniform sampler2D gridTexture;

vec3 getColorForAge(float age) {
    if (age < 0.001) return vec3(0.059, 0.059, 0.137);  // Background (dead cells)

    float t = age;
    vec3 young = vec3(0.0, 1.0, 0.8);      // Cyan
    vec3 mature = vec3(0.4, 0.2, 1.0);     // Purple
    vec3 ancient = vec3(1.0, 0.1, 0.3);    // Red

    if (t < 0.2) return mix(young, mature, t * 5.0);
    else if (t < 0.6) return mix(mature, ancient, (t - 0.2) / 0.4);
    else return ancient;
}

void main() {
    float age = texture(gridTexture, TexCoord).r;
    FragColor = vec4(getColorForAge(age), 1.0);
}
