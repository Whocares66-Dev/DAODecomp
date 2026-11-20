struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl(); int unk4, unk8, unkC; GRefCountBaseImpl(); };
struct GMatrix2D { int fields[6]; void SetIdentity() throw(); };
struct GFxTextImageDesc : GRefCountBaseImpl {
volatile int unk10; volatile int unk14; volatile int unk18; int unk1C; int unk20; int unk24;
    GMatrix2D matrix;
    virtual ~GFxTextImageDesc(); virtual void vf04();
    GFxTextImageDesc();
};
// Initializes the image descriptor fields and its transformation matrix.
// FUNCTION: 0x00920540
GFxTextImageDesc::GFxTextImageDesc() { unk10 = 0; unk14 = 0; unk18 = 0; unk1C = 0; unk20 = 0; unk24 = 0; matrix.SetIdentity(); }

