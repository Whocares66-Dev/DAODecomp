namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void* unk0();
    virtual void* unk4();
    virtual void* unk8();
    virtual void* unkC();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
    virtual void* GetDevice();
};
}

namespace Graphics {
class MaterialLogicBlock {
public:
    void* SelectTechnique(void* device);
};

class MaterialSemantic {
public:
    void SelectTechnique();
    int pad0[8];
    MaterialLogicBlock* unk20;
    void* unk24;
};
}

// FUNCTION: 0x004F6AB0
void Graphics::MaterialSemantic::SelectTechnique()
{
    void* dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
    unk24 = unk20->SelectTechnique(dev);
}
