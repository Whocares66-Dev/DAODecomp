struct ShapeData {
    int pad0[0x41];
    float unk104;
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeMeshHeightFieldExtent(float extent);
private:
    int pad0[7];
    int unk1C;
    ShapeData* unk20;
    int unk24;
};
}

// FUNCTION: 0x005AF9B0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeMeshHeightFieldExtent(float extent)
{
    ShapeData* s = unk20;
    if (s && unk24 == 5) {
        s->unk104 = extent;
    }
}
