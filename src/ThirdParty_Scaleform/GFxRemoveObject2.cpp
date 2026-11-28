#include "GFxRemoveObject2.h"

class FUN_00917220
{
  public:
    char *unk0;
    unsigned unk4;
};

void *__fastcall FUN_00917640(FUN_00917220 *, unsigned, unsigned);

template <class T> class GArrayDataBase
{
  public:
    T *data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned);
};

struct Context
{
    char pad0[0x1c];
    char log[0xc];
    char *allocator;
    char pad2c[0x2b8];
    unsigned index;
    char pad2e8[4];
    GArrayDataBase<GFxRemoveObject2 *> arrays[1];
};

void FUN_009105E0(char *, const char *, int);

#include "gfx/GMatrix2D.h"

class GFxRelease;

struct GFxReleaseV
{
    void *f0;
    void(__fastcall *f1)(GFxRelease *, int);
};

class GFxRelease
{
  public:
    int unk0, unk4;
    GFxReleaseV *unk8;
};

struct Info
{
    int value;
    GRenderer::Cxform cx;
    GMatrix2D matrix;
    int unk3C;
    float unk40;
    int unk44;
    int unk48;
    short unk4C;
    char unk4E;
    char unk4F;
    GFxRelease *unk50;
    Info(int v)
    {
        unk40 = 0.0f;
        value = v;
        unk48 = 0x40000;
        unk50 = 0;
        unk4E = 0;
        unk4F = 0;
        unk44 = 0;
        unk4C = 0;
        unk3C = 0;
    }
};

// From src/ThirdParty_Scaleform/0x00911B20_FUN_00911B20.cpp
// FUNCTION: 0x00911B20
void __stdcall GFxRemoveObject2::FUN_00911B20(Context *ctx, int *input)
{
    FUN_00917220 *a = (FUN_00917220 *)(ctx->allocator + 0x10);
    void *p;
    if (a->unk4 >= 12)
    {
        p = a->unk0;
        a->unk0 += 12;
        a->unk4 -= 12;
    }
    else
        p = FUN_00917640(a, a->unk4, 12);
    GFxRemoveObject2 *obj = p ? new (p) GFxRemoveObject2 : 0;
    obj->FUN_0094DAD0(ctx, *input);
    FUN_009105E0(ctx->log, "  RemoveObject2(%d)\n", obj->unk4);
    GArrayDataBase<GFxRemoveObject2 *> *arr = &ctx->arrays[ctx->index];
    unsigned n = arr->size + 1;
    arr->Resize(n);
    arr->data[n - 1] = obj;
}

// From src/ThirdParty_Scaleform/0x0094DB70_FUN_0094DB70.cpp
// FUNCTION: 0x0094DB70
void GFxRemoveObject2::NoOp_4(void *p)
{
    Receiver *receiver = (Receiver *)p;
    Value4 value = *(Value4 *)&unk8;
    receiver->FUN_00965110(unk4, value);
}

// From src/ThirdParty_Scaleform/0x0094EE90_FUN_0094EE90.cpp
// FUNCTION: 0x0094EE90
void GFxRemoveObject2::vf10(void *param, int value)
{
    GFxContext *context = (GFxContext *)param;
    Info info(value);
    GFxCharacter *p = context->FUN_00967120(&info.cx, &info.value, unk4, unk8, 0);
    if (p)
        p->FUN_0094D950(&info.cx, context, info.value);
    if (info.unk50)
        info.unk50->unk8->f1(info.unk50, 0);
}
