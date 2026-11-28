#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <stddef.h>
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
__declspec(noinline) float FUN_00915B20(float x)
{
    union {
        double d;
        unsigned __int64 bits;
    } u;
    u.d = x;
    unsigned __int64 sign = u.bits & 0x8000000000000000ui64;
    u.bits &= 0x7fffffffffffffffi64;
    u.d = u.d / 20.0;
    u.bits |= sign;
    return (float)u.d;
}
struct Input
{
    char pad[0x78];
    struct State *unk78;
    unsigned char unk7c;
};
struct State
{
    char pad[0x294];
    unsigned char unk294;
};
struct Object;
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    Dispatch *unk8;
};
struct Value
{
    unsigned char type;
    char pad[3];
    unsigned char data;
    void FUN_00983360();
};
struct GASValue : Value
{
    void FUN_00984200(Object *);
};
struct GASRectangleObject
{
    int unk0, unk4, unk8;
    char pad[0x24];
    GASRectangleObject(Input *) throw();
    void FUN_009A60A0(Input *, double *);
    __forceinline void *operator new(size_t n) throw()
    {
        GASRectangleObject *p = (GASRectangleObject *)GMemory::Alloc(n);
        if (p)
        {
            p->unk4 = 0x56471e89;
            p->unk8 = 0x9fe1234a;
        }
        return p;
    }
};

struct Rect
{
    float x, y, w, h;
};
class GFxASCharacter
{
  public:
    bool vfunction62(int, GASValue *, int);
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
    virtual Input *v22();
    char pad[0x88];
    unsigned short unk8c;
    char pad8e[0xe];
    Rect *unk9c;
};
class GFxButtonCharacter : public GFxASCharacter
{
  public:
    bool vfunction62(int, GASValue *, int);
};
// Retrieves a button character property, including its rectangle and a flag.
// FUNCTION: 0x00971140
bool GFxButtonCharacter::vfunction62(int id, GASValue *value, int arg)
{
    if (GFxASCharacter::vfunction62(id, value, arg))
        return true;
    switch (id)
    {
    case 0x45:
        if (v22()->unk78->unk294 == 1)
        {
            unsigned char b = (unk8c >> 11) & 1;
            value->FUN_00983360();
            value->data = b;
            value->type = 2;
            return true;
        }
        break;
    case 0x24:
        if (v22()->unk7c >= 8)
        {
            if (unk9c)
            {
                Input *input = v22();
                GASRectangleObject *obj = new GASRectangleObject(input);
                Rect *r = unk9c;
                double rect[4];
                double y = FUN_00915B20(r->y);
                double right = FUN_00915B20(unk9c->w + unk9c->x);
                double bottom = FUN_00915B20(unk9c->h + unk9c->y);
                double x = FUN_00915B20(unk9c->x);
                rect[0] = x;
                rect[1] = y;
                rect[2] = right;
                rect[3] = bottom;
                obj->FUN_009A60A0(input, rect);
                value->FUN_00984200((Object *)obj);
                if (obj)
                    ((Object *)obj)->unk8->release((Object *)obj, 0);
            }
            else
            {
                value->FUN_00983360();
                value->type = 0;
            }
            return true;
        }
        break;
    }
    return false;
}
