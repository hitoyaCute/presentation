#version 110

uniform sampler2D texture;       
uniform vec2 pixelSize;          

varying vec2 texCoord;

float luma(vec3 color) {
    return dot(color, vec3(0.299, 0.587, 0.114));
}

void main() {
    vec3 rgbM  = texture2D(texture, texCoord).rgb;
    
    vec2 dir = pixelSize * 0.5;
    vec3 rgbNW = texture2D(texture, texCoord + vec2(-dir.x, -dir.y)).rgb;
    vec3 rgbNE = texture2D(texture, texCoord + vec2(dir.x, -dir.y)).rgb;
    vec3 rgbSW = texture2D(texture, texCoord + vec2(-dir.x, dir.y)).rgb;
    vec3 rgbSE = texture2D(texture, texCoord + vec2(dir.x, dir.y)).rgb;
    
    float lumaM  = luma(rgbM);
    float lumaNW = luma(rgbNW);
    float lumaNE = luma(rgbNE);
    float lumaSW = luma(rgbSW);
    float lumaSE = luma(rgbSE);
    
    float lumaMin = min(lumaM, min(min(lumaNW, lumaNE), min(lumaSW, lumaSE)));
    float lumaMax = max(lumaM, max(max(lumaNW, lumaNE), max(lumaSW, lumaSE)));
    
    if (lumaMax - lumaMin < max(0.05, lumaMax * 0.1)) {
        gl_FragColor = vec4(rgbM, 1.0);
    } else {
        vec3 rgbB = (rgbNW + rgbNE + rgbSW + rgbSE) * 0.25;
        gl_FragColor = vec4(rgbB, 1.0);
    }
}

