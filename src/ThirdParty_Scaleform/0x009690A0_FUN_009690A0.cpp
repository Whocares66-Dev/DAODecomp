namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
float FUN_00915B20(float);
float FUN_00920110(float);
struct State;
bool __fastcall FUN_009DB930(State *);
void __fastcall FUN_009DB760(void *);
struct GFxDrawingContext;
struct RefVtbl
{
    void *unk0;
    void(__fastcall *Release)(GFxDrawingContext *, int);
};
struct Object
{
    unsigned char FUN_009DB870(float, int, unsigned char, unsigned, unsigned, unsigned, float);
};
struct GFxDrawingContext : Object
{
    int unk0;
    int unk4;
    RefVtbl *unk8;
    char padC[0x84];
    GFxDrawingContext() throw();
    void FUN_009DB990(float, int, bool, unsigned, unsigned, unsigned, float);
};
inline void *operator new(unsigned, void *p) throw()
{
    return p;
}
struct GFxSprite
{
    char pad[0x1b4];
    GFxDrawingContext *unk1B4;
    void FUN_00966B30(bool);
    void FUN_009690A0(float, int, bool, unsigned, unsigned, unsigned, float);
};
// Sets or clears the drawing context line style.
// FUNCTION: 0x009690A0
void GFxSprite::FUN_009690A0(float width, int color, bool hint, unsigned scale, unsigned cap, unsigned join,
                             float miter)
{
    if (!unk1B4)
    {
        void *mem = GMemory::Alloc(0x90);
        GFxDrawingContext *p;
        if (mem)
        {
            ((GFxDrawingContext *)mem)->unk4 = 0x56471e89;
            ((GFxDrawingContext *)mem)->unk8 = (RefVtbl *)0x9fe1234a;
            p = new (mem) GFxDrawingContext;
        }
        else
            p = 0;
        if (unk1B4)
            unk1B4->unk8->Release(unk1B4, 0);
        unk1B4 = p;
    }
    if (color & 0xff000000)
    {
        if (width <= 0.0f)
            width = FUN_00915B20(1.0f);
        GFxDrawingContext *p = unk1B4;
        width = FUN_00920110(width);
        if (!((Object *)p)->FUN_009DB870(width, color, hint, scale, cap, join, miter))
        {
            FUN_00966B30(false);
            unk1B4->FUN_009DB990(width, color, hint, scale, cap, join, miter);
        }
    }
    else if (!FUN_009DB930((State *)unk1B4))
    {
        FUN_00966B30(false);
        FUN_009DB760(unk1B4);
    }
}
