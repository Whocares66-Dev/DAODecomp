#include <windows.h>

namespace GMemory
{
void __stdcall Free(void *);
}
void __cdecl FUN_0094D0E0(void *);
struct ArrayA
{
    void *data;
    int a, b;
    void FUN_009478A0(int);
    ~ArrayA() throw()
    {
        FUN_009478A0(0);
        if (data)
            GMemory::Free(data);
    }
};
struct ArrayB
{
    void *data;
    int a, b;
    void FUN_00947970(int);
    ~ArrayB() throw()
    {
        FUN_00947970(0);
        if (data)
            GMemory::Free(data);
    }
};
struct Item
{
    char pad[0xc];
    void FUN_00944880();
    ~Item() throw()
    {
        FUN_00944880();
    }
};
class GFxShapeBase
{
  public:
    virtual ~GFxShapeBase() throw();
    char pad[0x2c];
};
class GFxShapeWithStyles : public GFxShapeBase
{
  public:
    Item a;
    char pad3C[0x10];
    int unk4C;
    Item b;
    ArrayA c;
    ArrayB d;
    virtual ~GFxShapeWithStyles() throw();
};
// Destroys the shape's style arrays and base resources.
// From src/ThirdParty_Scaleform/0x0094D200_FUN_0094D200.cpp
// FUNCTION: 0x0094D200
GFxShapeWithStyles::~GFxShapeWithStyles() throw()
{
    FUN_0094D0E0(&unk4C);
}

namespace GMemory
{
void __stdcall Free(void *);
}
struct Ref
{
    int a, b;
    long count;
};
__forceinline void Release(Ref *p)
{
    if (InterlockedExchangeAdd(&p->count, -1) - 1 == 0)
        GMemory::Free(p);
}
struct Value
{
    int type;
    Ref *ref;
    Ref *other;
};
struct RefPtr
{
    Ref *ptr;
    int FUN_0090EEA0();
};
struct Interface;
typedef void(__thiscall *Method)(Interface *, unsigned, int);
struct InterfaceTable
{
    void *f0;
    void(__thiscall *f1)(Interface *, void *, int);
    Method f2;
};
struct Interface
{
    InterfaceTable *table;
};
struct Context
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual unsigned f5c();
};
struct Field
{
    int FUN_00983120(unsigned);
};
struct Object
{
    char pad[12];
    RefPtr ref;
    char pad10[44];
    Field unk3c;
    char pad40[12];
    Interface *unk4c;
};
struct Data
{
    char pad[16];
    int *unk10;
    void FUN_0091DDC0(Object **, Value *);
};
int **__fastcall FUN_0090F280(int **);
struct Owner
{
    char pad[36];
    Context *unk24;
    void FUN_0094E2A0(Object *, Data *, Ref **);
};
// Processes values and forwards the resulting data to the associated interface.
// From src/ThirdParty_Scaleform/0x0094E2A0_FUN_0094E2A0.cpp
// FUNCTION: 0x0094E2A0
void Owner::FUN_0094E2A0(Object *obj, Data *data, Ref **input)
{
    Object *const original = obj;
    if (original->ref.FUN_0090EEA0())
    {
        Value v;
        v.type = 5;
        v.ref = original->ref.ptr;
        InterlockedExchangeAdd(&v.ref->count, 1);
        v.other = *input;
        InterlockedExchangeAdd(&v.other->count, 1);
        FUN_0090F280((int **)&obj);
        data->FUN_0091DDC0(&obj, &v);
        original->unk4c->table->f1(original->unk4c, (char *)obj + 12, data->unk10[4]);
        unsigned n = unk24->f5c();
        Interface *target = original->unk4c;
        Method *slot = &target->table->f2;
        int value = original->unk3c.FUN_00983120(n);
        (*slot)(target, n, value);
        Release((Ref *)obj);
        Release(v.other);
        Release(v.ref);
    }
}

template <class T> class GPoint
{
  public:
    T x, y;
    GPoint()
    {
    }
    GPoint(T a, T b) : x(a), y(b)
    {
    }
};
class GMatrix2D
{
  public:
    float M00, unk4, unk8, M10, unk10, unk14;
    void SetIdentity();
    GMatrix2D()
    {
    }
    GMatrix2D(const GMatrix2D &o)
    {
        *this = o;
    }
    GMatrix2D &operator=(const GMatrix2D &o)
    {
        M00 = o.M00;
        unk4 = o.unk4;
        unk8 = o.unk8;
        M10 = o.M10;
        unk10 = o.unk10;
        unk14 = o.unk14;
        return *this;
    }
    void TransformByInverse(GPoint<float> *out, const GPoint<float> &v) const;
};
struct Viewport
{
    char pad[0x918];
    GPoint<float> pos;
};
struct AnonymousThis
{
    void FUN_0097B040(GMatrix2D *);
};
struct NodeReal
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
    virtual Viewport *GetViewport();
    char pad[0x24 - 4];
    AnonymousThis *parent;
    char pad2[0x48 - 0x28];
    GMatrix2D matrix;
};
struct Holder
{
    NodeReal *node;
    bool flag;
    char pad[0x18 - 5];
    float dx, dy;
    void FUN_0094FAA0(bool b);
};

// Updates the flag and, when cleared, computes offsets from the
// inverse-transformed position.
// From src/ThirdParty_Scaleform/0x0094FAA0_FUN_0094FAA0.cpp
// FUNCTION: 0x0094FAA0
void Holder::FUN_0094FAA0(bool b)
{
    flag = b;
    if (!b)
    {
        GMatrix2D m;
        m.SetIdentity();
        NodeReal *n = node;
        AnonymousThis *par = n->parent;
        if (par)
        {
            GMatrix2D t;
            t.SetIdentity();
            par->FUN_0097B040(&t);
            m = t;
        }
        Viewport *vp = n->GetViewport();
        const GPoint<float> &pos = vp->pos;
        GPoint<float> in(pos.x, pos.y), out;
        m.TransformByInverse(&out, in);
        GMatrix2D local(n->matrix);
        dx = local.unk8 - out.x;
        dy = local.unk14 - out.y;
    }
}
