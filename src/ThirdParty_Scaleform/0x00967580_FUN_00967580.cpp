struct GMatrix2D
{
    float v[6];
    void SetIdentity();
};
namespace GRenderer
{
struct Cxform
{
    float v[8];
    Cxform();
};
} // namespace GRenderer
struct GFxSprite;
struct Context
{
    char pad[0x1c];
    void *unk1C;
    void FUN_009D69C0(int *);
    void FUN_009D6A40();
};
struct Object
{
    void FUN_009DBD30(int *, GMatrix2D *, GRenderer::Cxform *, int, bool);
};
struct AnonymousThis
{
    void FUN_009DAEB0(int *);
};
struct GFxSprite
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    char pad4[0x64];
    unsigned short unk68;
    char pad6a[0xa];
    Context *unk74;
    char pad78[0x14];
    unsigned short unk8C;
    char pad8e[0x16];
    AnonymousThis unkA4;
    char padA8[0x10c];
    Object *unk1B4;
    char pad1b8[0xc];
    int *unk1C4;
    int *FUN_00965460();
    void FUN_009665D0(void *);
    void FUN_0097B040(GMatrix2D *);
    void FUN_0097B100(GRenderer::Cxform *);
    int FUN_0097B140();
    void FUN_00967580(int *);
};
void __fastcall FUN_009D69C0(int *, void *, int *);
void __fastcall FUN_009D6A40(int *);
void __fastcall FUN_009DAEB0(int *, void *, int *);
void __fastcall FUN_009DBD30(void *, void *, int *, GMatrix2D *, GRenderer::Cxform *, int, bool);
// Draws the sprite and its associated display objects.
// FUNCTION: 0x00967580
void GFxSprite::FUN_00967580(int *p)
{
    unsigned short flags = unk8C;
    if ((flags & 3) == 1 || (flags & 0x8000))
    {
        int old = p[7];
        p[7] = (int)unk74->unk1C + 0x1c;
        int *item = FUN_00965460();
        bool pushed = false;
        if (item)
        {
            if ((*(bool(__thiscall ***)(int *))item)[0x98 / 4](item) && !(*(unsigned char *)((char *)item + 0x1c8) & 4))
            {
                ((Context *)p)->FUN_009D69C0(item);
                pushed = true;
            }
            else
                FUN_009665D0(0);
        }
        if (unk1B4)
        {
            GMatrix2D m;
            m.SetIdentity();
            FUN_0097B040(&m);
            GRenderer::Cxform c;
            FUN_0097B100(&c);
            int x = FUN_0097B140();
            unk1B4->FUN_009DBD30(p, &m, &c, x, unk68 > 0);
        }
        if (!unk1C4)
            unkA4.FUN_009DAEB0(p);
        else
        {
            int *r = *(int **)(*p + 0x14);
            (*(void(__thiscall ***)(int *, int *))r)[0x30 / 4](r, unk1C4 + 2);
            unkA4.FUN_009DAEB0(p);
            r = *(int **)(*p + 0x14);
            (*(void(__thiscall ***)(int *))r)[0x34 / 4](r);
        }
        p[7] = old;
        v58();
        if (pushed)
            ((Context *)p)->FUN_009D6A40();
    }
}
