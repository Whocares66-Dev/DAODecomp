namespace Graphics {
void* __cdecl GetSubmitDriver();
}
void __cdecl operator_delete(void* p);

class SubmitDriver {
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
    virtual void unk16(void* a);
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23(void* a);
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27(void* a);
};

class Resource {
public:
    virtual void Release(int flags);
};

namespace GUI {
class GUIMap {
public:
    char pad0[0xd0];
    void* unkD0;
    void* unkD4;
    void* unkD8;
    void* unkDC;
    void* unkE0;
    void* unkE4;
    void ReleaseMaskResources();
};
}

// FUNCTION: 0x0072F220
void GUI::GUIMap::ReleaseMaskResources()
{
    SubmitDriver* drv = (SubmitDriver*)Graphics::GetSubmitDriver();
    if (unkD4 != 0) {
        drv->unk27(unkD4);
        unkD4 = 0;
    }
    if (unkD0 != 0) {
        drv->unk23(unkD0);
        unkD0 = 0;
    }
    if (unkE0 != 0) {
        drv->unk16(unkE0);
        unkE0 = 0;
    }
    if (unkE4 != 0) {
        operator_delete(unkE4);
        unkE4 = 0;
    }
    if (unkDC != 0) {
        ((Resource*)unkDC)->Release(1);
        unkDC = 0;
    }
    if (unkD8 != 0) {
        ((Resource*)unkD8)->Release(1);
        unkD8 = 0;
    }
}
