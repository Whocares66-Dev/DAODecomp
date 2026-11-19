namespace std {
class wstring {
public:
    wstring(void* s);
    ~wstring();
    void operator=(const wstring& other);
private:
    int pad[7];
};
}

class ShapeData {
public:
    char pad0[0x71];
    bool flag71;
    char pad1[2];
    std::wstring materialName;
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapePhysicsMaterialName(void* wideName);
private:
    int pad0[8];
    ShapeData* unk20;
};
}

// FUNCTION: 0x005AF8C0
void GraphicsStructures::PHYToBlueprintBuilder::SetShapePhysicsMaterialName(void* wideName)
{
    if (unk20 != 0) {
        std::wstring local(wideName);
        ShapeData* p = unk20;
        p->materialName = local;
        p->flag71 = true;
    }
}
