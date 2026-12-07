#version 330 core
in  vec3 ourColor;
in  vec2 TexCoord;
in  vec3 FragPos;
in  vec3 Normal;
out vec4 FragColor;

uniform vec3      Color;
uniform int       useTexture;   // 0 = color plano, 1 = textura
uniform sampler2D tex;

uniform float     dayTime;      // 1.0 = día, 0.0 = noche
uniform int       isFlag;       // 0 = normal, 1 = tela bandera, 2 = halo nocturno

const int MAX_FLAG_LIGHTS = 64;
uniform int   flagLightCount;
uniform vec3  flagLightPos[MAX_FLAG_LIGHTS];
uniform float flagLightPower[MAX_FLAG_LIGHTS];

void main()
{
    vec4 baseColor;

    if (useTexture == 1)
    {
        vec4 t = texture(tex, TexCoord);
        vec3 fondo = vec3(0.85, 0.85, 0.85);
        baseColor = vec4(mix(fondo, t.rgb, t.a), 1.0);
    }
    else
    {
        baseColor = vec4(Color, 1.0);
    }

    float night = 1.0 - dayTime;  // 0 de día, 1 de noche

    if (isFlag == 1)
    {
        // ── Tela roja: emisión brillante de noche ─────────────
        // El color base viene del VAO (rojo). De noche añadimos
        // un halo naranja-rojizo intenso.
        vec3 base = ourColor;   // rojo del VAO
        vec3 emit = vec3(1.0, 0.28, 0.0) * night * 2.8;
        FragColor  = vec4(clamp(base + emit, 0.0, 1.0), 1.0);
    }
    else if (isFlag == 2)
    {
        // ── Halo aditivo: alpha codificado en ourColor.b ──────
        float grad = clamp(ourColor.b, 0.0, 1.0);
        grad = pow(grad, 1.1);

        float haloAlpha = grad * night * 2.6;
        vec3 haloColor = vec3(1.0, 0.95, 0.30) * (1.5 + 0.9 * night);
        FragColor = vec4(haloColor, haloAlpha);
    }
    else
    {
        // ── Escena normal + luz dinámica de banderas ──────────
        float ambient = 0.12 + 0.88 * dayTime;
        vec3 lit = baseColor.rgb * ambient;

        vec3 N = normalize(Normal);
        float lampWeight = 0.20 * night; // misma intensidad en dia y noche

        for (int i = 0; i < flagLightCount; ++i)
        {
            vec3 toL = flagLightPos[i] - FragPos;
            float d = length(toL);
            vec3 L = toL / max(d, 0.0001);

            float diffuse = max(dot(N, L), 0.0);
            float omni = 0.24;
            float atten = flagLightPower[i] / (1.0 + 0.35 * d + 0.90 * d * d);

            vec3 warmLight = vec3(1.0, 0.93, 0.70);
            lit += baseColor.rgb * warmLight * (omni + diffuse) * atten * lampWeight;
        }

        FragColor = vec4(clamp(lit, 0.0, 1.0), baseColor.a);
    }
}
