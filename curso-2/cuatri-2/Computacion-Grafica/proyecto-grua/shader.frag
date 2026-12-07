#version 330 core

in vec3 ourNormal;
in vec3 FragPos;
in vec3 ourColor;
in vec2 TexCoord;

out vec4 FragColor;

uniform vec3 viewPos;
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 luzDir;
uniform vec3 luzBrazoPos;
uniform vec3 luzBrazoDir;
uniform sampler2D ourTexture;
uniform int usaTextura;
uniform float alphaObj; 




void main()
{
    vec3 normal    = normalize(ourNormal);
    vec3 vectorFragCam = normalize(viewPos - FragPos);

    // color base: textura o color del vertice
    vec4 texColor = texture(ourTexture, TexCoord);
    if (usaTextura == 1 && texColor.a < 0.1) discard;
    vec3 baseColor = (usaTextura == 1) ? texColor.rgb : ourColor;

    // ── AMBIENTE ──────────────────────────────────────────────────
    vec3 ambiente = 0.35 * lightColor;

    // ── LUZ BASE (foco delantero) ─────────────────────────────────
    vec3 DifusaBase  = vec3(0.0);
    vec3 EspecularBase = vec3(0.0);

    vec3 vectorLuzFrag = normalize(FragPos - lightPos);
    float anguloBase = acos(clamp(dot(vectorLuzFrag, normalize(luzDir)), -1.0, 1.0));

    if (anguloBase < radians(35.0))
    {
        vec3 vectorFragLuz = normalize(lightPos - FragPos);
        float diff    = max(dot(normal, vectorFragLuz), 0.0);
        DifusaBase   = diff * lightColor * 5.0;

        vec3 reflectDir = reflect(-vectorFragLuz, normal);
        float spec      = pow(max(dot(vectorFragCam, reflectDir), 0.0), 128);
        EspecularBase    = 1.0 * spec * lightColor;
    }

    // ── LUZ BRAZO (foco en la punta) ─────────────────────────────
    vec3 difusaBrazo  = vec3(0.0);
    vec3 EspecularBrazo = vec3(0.0);

    vec3 vectorLuzBrazo = normalize(FragPos - luzBrazoPos);
    float anguloBrazo = acos(clamp(dot(vectorLuzBrazo, normalize(luzBrazoDir)), -1.0, 1.0));

    if (anguloBrazo < radians(25.0))
    {
      

        vec3 vectorBrazoLuz = normalize(luzBrazoPos - FragPos);
        float diffB    = max(dot(normal, vectorBrazoLuz), 0.0);
        difusaBrazo   = diffB * vec3(1.0, 0.95, 0.8);

        vec3 reflectDirB = reflect(-vectorBrazoLuz, normal);
        float specB      = pow(max(dot(vectorFragCam, reflectDirB), 0.0), 64);
        EspecularBrazo    = 0.5 * specB * vec3(1.0, 0.95, 0.8);
    }

    // ── RESULTADO FINAL ───────────────────────────────────────────
    vec3 result = (ambiente + DifusaBase + EspecularBase + difusaBrazo + EspecularBrazo) * baseColor;
    FragColor   = vec4(result, alphaObj);
}
