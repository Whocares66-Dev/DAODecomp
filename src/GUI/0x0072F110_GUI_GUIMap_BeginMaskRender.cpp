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
    virtual void unk11(int a);
    virtual void unk12(float a, float b, float c, float d);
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
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68(int a);
    virtual void SetState(int a, int b);
};

void __cdecl SetRenderTarget(void* view, unsigned int slot);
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
    char pad[4];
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
    char pad2[0xe0 - 0xcc];
    int unk0;
    void BeginMaskRender(bool clear);
};
}

// FUNCTION: 0x0072F110
void GUI::GUIMap::BeginMaskRender(bool clear)
{
    if (!maskActive) {
        maskActive = true;
        SmartData::Attribute* attr = holder.GetDword_0x0()->Get();
        Renderer::Target* view = attr->GetValue();
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Renderer::Target* target = mgr->GetTarget();
        Renderer::SetRenderTarget(view, 0);
        if (clear) {
            target->unk12(0.0f, 0.0f, 0.0f, 0.0f);
            target->unk11(1);
        }
        target->unk68(unk0);
    }
}
