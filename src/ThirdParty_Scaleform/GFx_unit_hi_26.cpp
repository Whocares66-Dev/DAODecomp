namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
class GASStringObject
{
  public:
    int unk0, unk4, unk8, unkC;
    struct Interface
    {
        struct VTable
        {
            int pad[12];
            void(__thiscall *call)(Interface *, void *, void *, void *, void *);
        } *vtable;
    } iface;
    int pad14[8];
    GASStringObject(int);
};
inline void *operator new(unsigned, void *p)
{
    return p;
}
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
};
class Input;
__forceinline void *initflag(Input **p)
{
    *(unsigned char *)p = 0;
    return p;
}
__forceinline void *initvalue(Value *p)
{
    p->type = 10;
    return p;
}
struct Input
{
    int pad[30];
    char *unk78;
};
// Allocates a string object and initializes it through its interface.
// From src/ThirdParty_Scaleform/0x009B5700_FUN_009B5700.cpp
// FUNCTION: 0x009B5700
GASStringObject *__stdcall FUN_009B5700(Input *input)
{
    GASStringObject *p = (GASStringObject *)GMemory::Alloc(0x34);
    Input *__restrict saved = input;
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        p = new (p) GASStringObject((int)saved);
    }
    else
        p = 0;
    Value value;
    GASStringObject::Interface::VTable *__restrict vt = p->iface.vtable;
    initflag(&input);
    initvalue(&value);
    vt->call(&p->iface, &saved->unk78, saved->unk78 + 0x238, &value, &input);
    if (value.type >= 5)
        value.FUN_00983360();
    return p;
}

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
struct GASValue
{
    unsigned char type;
    void FUN_00984200(Object *);
};
Object *FUN_0093ACF0();
void FUN_009A60A0();
typedef Object *(__thiscall *CreateObject)(void *, Object *, void *, int, int);
typedef void(__thiscall *SetRect)(Object *, char *, double *);
struct Rect
{
    double x, y, z, w;
};
__forceinline Rect convert(float *v)
{
    Rect r = {v[0], v[1], v[2], v[3]};
    return r;
}
// Creates a rectangle object, fills its properties, and assigns it to the
// result.
// From src/ThirdParty_Scaleform/0x009BD810_FUN_009BD810.cpp
// FUNCTION: 0x009BD810
GASValue *__cdecl FUN_009BD810(GASValue *out, char *context, float *values)
{
    out->type = 0;
    char *data = *(char **)(context + 0x78);
    Object *value = ((CreateObject)FUN_0093ACF0)(context, *(Object **)(data + 0x280), data + 0x4c, 0, -1);
    Rect d = convert(values);
    ((SetRect)FUN_009A60A0)(value, context, &d.x);
    out->FUN_00984200(value);
    if (value)
        value->unk8->release(value, 0);
    return out;
}

struct RefCount;
struct RefThingCtor
{
    int tag;
    RefCount *value;
    int extra1, extra2;
    RefThingCtor *FUN_00982C00(RefCount *);
    void FUN_00983360();
};
void *__fastcall FUN_0097B210(void *);
typedef int(__thiscall *TypeFn)(void *);
typedef void *(__thiscall *GetFn)(void *);
typedef void(__thiscall *VisitFn)(void *, void *, RefThingCtor *, int);
struct Entry
{
    int key;
    void *value;
};
struct Collection
{
    Entry *entries;
    unsigned count;
};
__forceinline bool IsType(unsigned n)
{
    switch (n)
    {
    case 2:
    case 3:
    case 4:
    case 5:
        return true;
    default:
        return false;
    }
}
// Visits entries whose type is between 2 and 5 and whose associated value is
// present.
// From src/ThirdParty_Scaleform/0x009DB0C0_FUN_009DB0C0.cpp
// FUNCTION: 0x009DB0C0
void __fastcall FUN_009DB0C0(Collection *self, void *, void *visitor, int unused)
{
    for (unsigned i = 0; i < self->count; ++i)
    {
        void *item = self->entries[i].value;

        if (IsType(((TypeFn)(*(void ***)item)[37])(item)) &&
            *(int *)((char *)*(void **)((GetFn)(*(void ***)item)[2])(item) + 0x14))
        {
            RefThingCtor temp;
            void **visitorVt = *(void ***)visitor + 1;
            ((VisitFn)*visitorVt)(visitor, ((GetFn)(*(void ***)item)[2])(item),
                                  temp.FUN_00982C00((RefCount *)FUN_0097B210(item)), 0);
            if ((unsigned char)temp.tag >= 5)
                temp.FUN_00983360();
        }
    }
}

class GNewOverrideBase
{
};
struct GRendererNode
{
    GRendererNode *unk0;
    GRendererNode *unk4;
    GRendererNode(GRendererNode *list)
    {
        unk4 = list->unk4;
        unk0 = list;
        list->unk4->unk0 = this;
        list->unk4 = this;
    }
};
class GTexture : public GNewOverrideBase
{
  public:
    GTexture(GRendererNode *list) : unk4(1), node(list)
    {
    }
    virtual ~GTexture();
    virtual bool InitDynamicTexture(int, int, int, int, int, int) = 0;
    virtual bool InitTexture(void *, int, int) = 0;
    virtual bool InitTextureFromFile(char *, int, int) = 0;
    virtual void Update(int, int, void *, void *) = 0;
    virtual void vf14() = 0;
    virtual void isValid() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    int unk4;
    GRendererNode node;
};
class GTextureImplNode : public GTexture
{
  public:
    GTextureImplNode(GRendererNode *list);
    virtual ~GTextureImplNode();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    void *unk10;
    char unk14;
    void *unk18;
};
// From src/ThirdParty_Scaleform/0x00A276F0_GTextureImplNode_GTextureImplNode.cpp
// FUNCTION: 0x00A276F0
GTextureImplNode::GTextureImplNode(GRendererNode *list) : GTexture(list), unk10(0), unk14(0), unk18(0)
{
}
