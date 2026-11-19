namespace GraphicsStructures {

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

class ShapeData {
public:
    char pad0[0x30];
    Vec4f pos;
    char pad1[0xa0];
    float field0xe0;
    float height;
};

class PHYToBlueprintBuilder {
public:
    void SetShapeHeight(float height);
private:
    char pad0[0x20];
    ShapeData* unk20;
    int unk24;
};

}

// FUNCTION: 0x005AF7E0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeHeight(float height)
{
    if (unk20 != 0 && unk24 == 3) {
        unk20->height = height;
        Vec4f v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = height * 0.5f + unk20->field0xe0;
        v.w = 1.0f;
        Vec4f* dst = &unk20->pos;
        if (dst != &v) {
            *dst = v;
        }
    }
}
