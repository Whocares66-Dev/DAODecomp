namespace Eclipse {
class IGraphicsInternal {
public:
    void RegisterObject(int obj);
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void AddShape();
private:
    char pad0[0x1c];
    Eclipse::IGraphicsInternal* graphics;
    int unk20;
    int unk24;
};
}

// FUNCTION: 0x005AEE20
void GraphicsStructures::PHYToBlueprintBuilder::AddShape()
{
    graphics->RegisterObject(unk20);
    unk20 = 0;
    unk24 = -1;
}
