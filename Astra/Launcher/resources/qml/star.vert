VARYING vec2 vUV;
VARYING vec4 vCustomData; // This will hold our instance info

// Wilhelm Lidblad Jerrestål (Använde chatGPT på detta eftersom jag kunde inget om shaders men ville ha det för att lösa ett problem.

void MAIN()
{
    POSITION = INSTANCE_MODELVIEWPROJECTION_MATRIX * vec4(VERTEX, 1.0);

    vUV = UV0;
    vCustomData = INSTANCE_DATA; // customData from calculateTableEntry ends up here
}
