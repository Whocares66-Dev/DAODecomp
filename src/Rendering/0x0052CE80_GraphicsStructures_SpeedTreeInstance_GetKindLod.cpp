namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    char pad0[0x78];
    int branchLod;
    int frondLod;
    int leafLod[2];
    char pad1[0xEC - 0x88];
    float kindAlpha[4];
    void GetKindLod(int kind, int* level, float* alpha, int slot);
};
}

// FUNCTION: 0x0052CE80
void GraphicsStructures::SpeedTreeInstance::GetKindLod(int kind, int* level, float* alpha, int slot)
{
    switch (kind) {
    case 1:
        *level = branchLod;
        *alpha = kindAlpha[0] / 255.0;
        return;
    case 2:
        *level = frondLod;
        *alpha = kindAlpha[1] / 255.0;
        return;
    case 4:
    case 8:
        *level = leafLod[slot];
        *alpha = kindAlpha[slot + 2] / 255.0;
        return;
    }
}
