namespace GraphicsStructures {
extern unsigned int ClothWindRandomSeed;
}

// FUNCTION: 0x00586770
float __stdcall RandomFloatInRange(float lo, float hi)
{
    GraphicsStructures::ClothWindRandomSeed = GraphicsStructures::ClothWindRandomSeed * 0x343fd + 0x269ec3;
    unsigned int r = (GraphicsStructures::ClothWindRandomSeed >> 0x10) & 0x7fff;
    float f = (float)(int)r * 3.0518509447574615e-05;
    return (hi - lo) * f + lo;
}
