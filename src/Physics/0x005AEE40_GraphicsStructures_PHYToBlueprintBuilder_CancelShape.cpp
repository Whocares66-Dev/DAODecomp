class ShapeData {
public:
    virtual ~ShapeData() {}
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void CancelShape();
private:
    int pad0[8];
    ShapeData* unk20;
    int unk24;
};
}

// FUNCTION: 0x005AEE40
void GraphicsStructures::PHYToBlueprintBuilder::CancelShape()
{
    if (unk20) {
        delete unk20;
        unk20 = 0;
    }
    unk24 = -1;
}
