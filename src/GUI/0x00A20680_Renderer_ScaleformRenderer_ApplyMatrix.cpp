// best attempt, score 4 (0 = match), Claude Haiku 5.5: NAME: 0x00977C90 ?Prepend@GMatrix2D@@QAEAAV1@ABV1@@Z cannot be right as a C++ name: it is a mangled linker symbol, and the truthful C++ spelling is member GMatrix2D::Prepend returning GMatrix2D& (the checker's only complaint). Bytes: 0 of 225 differ, score 4 (only the callee-name reference). Matching shape: the entry address must be written inline in the call args as (char*)this + (unk1A8 << 5) + 0x110 / + 0x114 (not via a local idx or ent pointer, which the compiler puts in eax); Prepend declared returning GMatrix2D&.
class GMatrix2D {
public:
    float a, b, c, d, tx, ty;
    GMatrix2D& Prepend(const GMatrix2D& m);
};

namespace Renderer {

class ScaleformRenderer {
public:
    class Device {
    public:
        virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
        virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
        virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
        virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
        virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
        virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
        virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
        virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
        virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
        virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
        virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
        virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
        virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
        virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
        virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
        virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
        virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67();
        virtual void slot68(); virtual void slot69(); virtual void slot70(); virtual void slot71();
        virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75();
        virtual void slot76(); virtual void slot77(); virtual void slot78();
        virtual void SetMatrixSlot(int a, int b, const void* m, int n);
    };

    int pad0[0x38 / 4];
    Device* unk38;
    int pad1[(0x110 - 0x3C) / 4];
    int unk110;
    int unk114;
    int pad2[(0x1A8 - 0x118) / 4];
    int unk1A8;
    int pad3[(0x1DC - 0x1AC) / 4];
    float unk1DC;
    float unk1E0;
    float unk1E4;
    float unk1E8;
    float unk1EC;
    float unk1F0;

    void ApplyMatrix(void* matrix);
};

}

struct Mat4Block {
    float m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10, m11, m12, m13, m14, m15;
};

// FUNCTION: 0x00A20680
void Renderer::ScaleformRenderer::ApplyMatrix(void* matrix)
{
    GMatrix2D t;
    t.a = unk1DC;
    t.b = unk1E0;
    t.c = unk1E4;
    t.d = unk1E8;
    t.tx = unk1EC;
    t.ty = unk1F0;
    t.Prepend(*(GMatrix2D*)matrix);

    Mat4Block mat;
    mat.m0 = t.a;
    int idx = unk1A8;
    mat.m1 = t.b;
    mat.m2 = 0.0f;
    mat.m3 = t.c;
    mat.m4 = t.d;
    mat.m5 = t.tx;
    mat.m6 = 0.0f;
    mat.m7 = t.ty;
    mat.m8 = 0.0f;
    mat.m9 = 0.0f;
    mat.m10 = 1.0f;
    mat.m11 = 0.0f;
    mat.m12 = 0.0f;
    mat.m13 = 0.0f;
    mat.m14 = 0.0f;
    mat.m15 = 1.0f;

    Device* dev = unk38;
    dev->SetMatrixSlot(*(int*)((char*)this + (unk1A8 << 5) + 0x110), *(int*)((char*)this + (unk1A8 << 5) + 0x114), &mat, 0x40);
}
