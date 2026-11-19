namespace GraphicsStructures {
class PHYToBlueprintBuilder;
}

class ShapeData {
public:
    int pad0[0x108 / 4];
    int unk108;
    bool unk10C;
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeMeshHeightFieldAxis(int axis);
private:
    int pad0[8];
    ShapeData* unk20;
    int unk24;
};
}

// FUNCTION: 0x005AF980
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeMeshHeightFieldAxis(int axis)
{
    ShapeData* s = this->unk20;
    if (s != 0 && this->unk24 == 5) {
        if (axis != 0) {
            s->unk10C = true;
        }
        s->unk108 = axis;
    }
}
