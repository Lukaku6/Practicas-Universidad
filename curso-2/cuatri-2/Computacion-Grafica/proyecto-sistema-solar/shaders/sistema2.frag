#version 330 core

in vec3 vColor;
in vec3 vNormal;
in vec3 vFragPos;
in vec2 vTexCoord;

out vec4 FragColor;

uniform sampler2D uTextura;       // Unidad 0: Tierra
uniform sampler2D uTexturaNubes;  // Unidad 1: Nubes 
uniform bool uUsaTextura;
uniform bool uUsaAlpha;
uniform bool uEsTierra;           // Flag para aplicar mezcla de nubes 

uniform vec3 uLightPos;
uniform bool uSunOn;
uniform bool uUseLighting;
uniform bool uIsSun;

void main()
{
    // Lógica para lo de la doble textura de la tierra (lo acabo de cambiar justo antes de mandartelo, Lucas)
    vec4 texSample = uUsaTextura ? texture(uTextura, vTexCoord) : vec4(vColor, 1.0); //Si uUsaTextura es verdadero, se usa el color de la textura, si no se usa el color del objeto
    
    // Si es la tierra y usamos textura, mezclamos con la textura de nubes de forma estática
    if (uUsaTextura && uEsTierra) {
        // Usamos vTexCoord directamente para las nubes, sin movimiento
        vec4 nubeSample = texture(uTexturaNubes, vTexCoord);
        
        // Mezclamos el color de la tierra con el de la nube usando el alpha de la nube
        // mix(fondo, frente, factor_mezcla)
        texSample.rgb = mix(texSample.rgb, nubeSample.rgb, nubeSample.a);
    }

    vec3 baseColor = texSample.rgb; // Saca el rgb
    float alpha = uUsaAlpha ? texSample.a : 1.0; //Si uUsaAlpha es verdadero, se usa texSample.a,activando alpha, esto hace que si una textura es un png que se pueda trasparentar, si no 1.0, que sería opaco
// Se pone texSample.a porque a es la componente alpha de RGBA, lo que se refiere a la transparencia

    if (!uUseLighting) { // Si está desactivado se dibuja con su color y ya returnea, sin hacer operaciones con la iluminacion
        FragColor = vec4(baseColor, alpha);
        return;
    }

    if (uIsSun) { // Si es el sol, no le afecta la luz se pone de color iluminado y ya está
        FragColor = vec4(baseColor, alpha);
        return;
    }

    // --- LÓGICA DE ILUMINACIÓN (Sin cambios) ---
    float ambientStrength = uSunOn ? 0.25 : 0.08; // Si el sol está encendido afecta a un nivel de 0.25 la luz ambiente, si no afecta a un 0.08
    vec3 ambient = ambientStrength * baseColor; // Reduce la intensidad de los colores en funcion de que tan lejos estén del sol

    vec3 N = normalize(vNormal); // Direccion a donde mira la cara del planeta
    vec3 L = normalize(uLightPos - vFragPos); // Es la dirección desde el fragmento actual hacia la posición de la luz
    float diff = max(dot(N, L), 0.0); //Utiliza la ley de Lambert mediante un producto punto. Esto devuelve un valor alto si la superficie mira directo al Sol y disminuye a medida que la superficie se inclina, llegando a 0.0 en la cara oculta
    vec3 diffuse = diff * baseColor; // Lo mismo que antes

    vec3 finalColor = ambient + (uSunOn ? diffuse : vec3(0.0)); //Si el sol está encendido se le suma la difusa y si está apagado solo se tiene en cuenta la ambiental

    FragColor = vec4(finalColor, alpha); // Variable de salida final que combina el color iluminado con el valor de transparencia (alpha) para pintar el píxel en la pantalla
}