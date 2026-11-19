namespace GraphicsStructures {
class ClothWind {
public:
    char pad0[0x84];
    float unk84;
    char pad1[0x0c];
    float unk94;
    char pad2[0x0c];
    float unkA4;
    char pad3[0x0c];
    float unkB4;
    float* GetWindVector(float* out);
};
}

// FUNCTION: 0x005865B0
float* GraphicsStructures::ClothWind::GetWindVector(float* out)
{
    out[0] = unk94 * unk84;
    out[1] = unkA4 * unk84;
    out[2] = unkB4 * unk84;
    return out;
}
