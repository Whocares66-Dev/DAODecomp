namespace Renderer {
class Target {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void SetState(int a, int b);
};

void __cdecl BindMainRenderTarget(unsigned char flag);
}

namespace SmartData {
class Attribute {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual Renderer::Target* GetValue();
    Attribute* Get();
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual Renderer::Target* GetTarget();
};
}

namespace Stub {
class Holder {
public:
    SmartData::Attribute* GetDword_0x0();
};
}

namespace GUI {
class GUIMap {
public:
    char pad0[0xc0];
    bool maskActive;
    char pad1[7];
    Stub::Holder holder;
    void EndMaskRender();
};
}

// FUNCTION: 0x0072F1B0
void GUI::GUIMap::EndMaskRender()
{
    if (maskActive) {
        maskActive = false;
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Renderer::Target* target = mgr->GetTarget();
        SmartData::Attribute* attr = holder.GetDword_0x0()->Get();
        Renderer::Target* t = attr->GetValue();
        t->unk4();
        Renderer::BindMainRenderTarget(1);
        target->SetState(0x21, 0x2e);
    }
}
