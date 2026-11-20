namespace Physics {
class MeshShapePrototype {
public:
    void SetMesh(void* mesh);
    void SetMesh(const void* mesh);
};
}

class CookedStream {
public:
    virtual void Process(int arg);
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeCookedData(void* cookedStream);
private:
    char pad0[0x20];
    Physics::MeshShapePrototype* unk20;
    int unk24;
};
}

// FUNCTION: 0x005AEDD0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeCookedData(void* cookedStream)
{
    if (unk20 != 0) {
        switch (unk24) {
        case 4:
            unk20->SetMesh(cookedStream);
            return;
        case 5:
            unk20->SetMesh((const void*)cookedStream);
            return;
        }
        if (cookedStream != 0) {
            ((CookedStream*)cookedStream)->Process(1);
        }
        return;
    }
    if (cookedStream != 0) {
        ((CookedStream*)cookedStream)->Process(1);
    }
}


