#include "gfx/GRefCount.h"
#include <new>
#include "GFxCSSFileLoaderAndParserImpl.h" // verified class header (tools/adopt.py)
#include <intrin.h>

class GASStyleSheetProto
{
  public:
    static void load(void *);
};
class FUN_00982E20
{
  public:
    bool Check(int);
};
class FUN_00982E40
{
  public:
    void Run(const char *, int, int);
};
extern const char DAT_00B50920[];
class GASEnvironment;
class Value
{
  public:
    unsigned char type;
    char pad1[3];
    union {
        unsigned char byteValue;
        int words[3];
    };
    void FUN_00983360();
};
class State
{
  public:
    bool FUN_00982E20(int);
    void FUN_00982E40(const char *, int, int);
    char *FUN_00983430(unsigned);
};
class RefObj
{
  public:
    char *data;
    int pad[2];
    int refs;
    void FUN_009802B0();
};
class GASStyleSheetObject;
struct Args
{
    int pad;
    Value *result;
    void *object;
    int padC[3];
    GASEnvironment *env;
    int count;
};
class LinkHolder
{
  public:
    void FUN_00954820(GASStyleSheetObject *, GFxCSSFileLoaderAndParserImpl *, const char *, int);
};
LinkHolder *__fastcall FUN_00930D10(GASEnvironment *);

struct ObjectData
{
    int unk0;
    int unk4;
};
class Object
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual bool vf28(int);
    int unk4[4];
    ObjectData *unk14;
    void FUN_009AE860();
    void FUN_009AE9C0(int, int, int);
};
// Calls the update helper when the virtual test succeeds and the stored value
// matches.

struct Data
{
    unsigned flags;
    int pad04[3];
    int unk10;
    short unk14;
    unsigned short unk16;
    int unk18;
    char pad1c;
    signed char unk1D;
    char pad1e[10];
    short unk28;
};
// Computes the distance outside the range described by the record.

class Obj
{
  public:
    void Set(int v);
    char pad0[0x14];
    int m14;
    char pad1[0x5C];
    unsigned char m74;
};

// From src/ThirdParty_Scaleform/0x009AD2E0_GASStyleSheetProto_load.cpp
// FUNCTION: 0x009AD2E0
void GASStyleSheetProto::load(void *volatile self)
{
    Args *a = (Args *)self;
    if (!((State *)a)->FUN_00982E20(0x1f))
    {
        ((State *)a)->FUN_00982E40(DAT_00B50920, 0, 0);
        return;
    }
    void *b = a->object;
    if (b)
    {
        GASStyleSheetObject *d = (GASStyleSheetObject *)((char *)b - 0x10);
        if (d)
        {
            if (!a->count)
            {
                Value *r = a->result;
                r->FUN_00983360();
                r->type = 2;
                r->byteValue = 0;
                return;
            }
            RefObj *str;
            ((GASValue *)((State *)((void *&)self))->FUN_00983430(0))->FUN_00983980((int *)&str, a->env, -1);
            GFxCSSFileLoaderAndParserImpl *mem = (GFxCSSFileLoaderAndParserImpl *)GMemory::Alloc(0x1c);
            GFxCSSFileLoaderAndParserImpl *p;
            if (mem)
            {
                GRefCountBaseImpl::InitNewRefCountMem(mem);
                p = ::new (mem) GFxCSSFileLoaderAndParserImpl;
            }
            else
                p = 0;
            FUN_00930D10(a->env)->FUN_00954820(d, p, str->data, 0);
            Value *r = a->result;
            r->FUN_00983360();
            r->type = 2;
            r->byteValue = 1;
            if (p)
            {
                void(__fastcall * release)(void *, int) =
                    *(void(__fastcall **)(void *, int))(*(char **)((char *)p + 8) + 4);
                release(p, 0);
            }
            RefObj *obj = str;
            obj->refs--;
            int *refs = &obj->refs;
            if (*refs == 0)
                obj->FUN_009802B0();
        }
    }
}

// From src/ThirdParty_Scaleform/0x009AE9C0_FUN_009AE9C0.cpp
// FUNCTION: 0x009AE9C0
void Object::FUN_009AE9C0(int a, int b, int c)
{
    if (vf28(a) && unk14->unk4 && c == unk14->unk4)
        FUN_009AE860();
}

// From src/ThirdParty_Scaleform/0x009AF220_FUN_009AF220.cpp
// FUNCTION: 0x009AF220
int __stdcall FUN_009AF220(Data *p, float value)
{
    float start = (float)p->unk10;
    bool flag = (p->flags >> 31) != 0;
    if (value >= start)
    {
        int width;
        try
        {
            width = flag ? p->unk16 : p->unk18;
        }
        catch (...)
        {
            throw;
        }
        float extra = (float)(flag ? p->unk1D : p->unk28);
        if (value < (double)width + start + extra)
            return 0;
    }
    return (int)(start - value);
}
