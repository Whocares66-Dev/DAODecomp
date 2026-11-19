namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
void* GetSubmitDriver();
}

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
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void ReleaseBuffer23(void* p);
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void ReleaseBuffer27(void* p);
};

namespace GraphicsStructures {
class FontGlyphBatch {
public:
    std::wstring name;
    int pad0;
    void* unk20;
    void* unk24;
    void* unk28;
    int pad1[(0x844 - 0x2c) / 4];
    int unk844;

    ~FontGlyphBatch();
};
}

// FUNCTION: 0x0055CAC0
GraphicsStructures::FontGlyphBatch::~FontGlyphBatch()
{
    if (unk20 != 0) {
        operator delete(unk20);
        unk20 = 0;
    }
    SubmitDriver* drv = (SubmitDriver*)Graphics::GetSubmitDriver();
    drv->ReleaseBuffer23(unk24);
    if (unk28 != 0) {
        SubmitDriver* drv2 = (SubmitDriver*)Graphics::GetSubmitDriver();
        drv2->ReleaseBuffer27(unk28);
        unk28 = 0;
    }
    unk844 = 0;
}
