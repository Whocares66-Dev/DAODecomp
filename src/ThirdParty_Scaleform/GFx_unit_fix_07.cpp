#include <windows.h>
#include <string.h>
#define _interlockedbittestandset crt_interlockedbittestandset
#define _interlockedbittestandreset crt_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#pragma intrinsic(_ReadWriteBarrier)
#include "gfx/GRefCount.h"
#include "GASLocalFrame.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"

// From src/ThirdParty_Scaleform/0x00981B70_FUN_00981B70.cpp
struct GASEnvironment;
struct Interface;
typedef GRefCountBaseImpl Ref;
struct FnRef
{
    Ref *unk0;
    Ref *unk4;
    unsigned char flags;
    unsigned char unk9;
    unsigned short unkA;
};
void __fastcall FUN_00980BF0(FnRef *) throw();
struct PropFlags
{
    __forceinline PropFlags()
    {
    }
    __forceinline const PropFlags &Set(unsigned char f)
    {
        flags = f;
        return *this;
    }
    unsigned char flags;
    __forceinline PropFlags(unsigned char f) : flags(f)
    {
    }
};
struct ObjectInterface
{
    virtual void v0() throw();
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual void v7() throw();
    virtual void v8() throw();
    virtual void v9() throw();
    virtual void v10() throw();
    virtual void v11() throw();
    virtual void v12(GASEnvironment **, unsigned *, Value *, const PropFlags &) throw();
    virtual void v13() throw();
    virtual void v14() throw();
    virtual void v15() throw();
    virtual void v16(FnRef *, GASEnvironment **) throw();
};
struct Node : Ref
{
    ObjectInterface object;
    Ref *unk14;
};
struct Args
{
    int unk0, unk4;
    Interface *unk8;
    int unkC, unk10, unk14;
    GASEnvironment *unk18;
    int unk1C, unk20;
    Value *FUN_00983430(unsigned) throw();
};
struct Interface
{
    virtual void v0() throw();
    virtual void v1() throw();
    virtual unsigned v2() throw();
    virtual void v3() throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual void v7() throw();
    virtual void v8() throw();
    virtual void v9() throw();
    virtual void v10() throw();
    virtual void v11() throw();
    virtual void v12() throw();
    virtual void v13() throw();
    virtual void v14() throw();
    virtual void v15() throw();
    virtual void v16() throw();
    virtual bool v17() throw();
    virtual void v18() throw();
    virtual void v19() throw();
    virtual void v20() throw();
    virtual Interface *v21() throw();
    GPtr<Node> unk4;
    int pad8[6];
    GPtr<Node> unk20;
    GPtr<Node> unk24;
    Interface *unk28;
};
struct GFxArrayData
{
    unsigned *data;
    unsigned size;
    int unk8;
    void FUN_00924320(unsigned) throw();
};
struct Data
{
    GASLocalFrame **data;
    unsigned size;
    void FUN_00951840(unsigned) throw();
};
struct RefStack
{
    Ref **top;
    Ref **bottom;
    int unk8;
    void FUN_00936220() throw();
    __forceinline void Pop()
    {
        Ref *q = *top;
        if (q)
            ((Ref *)q)->Release();
        --top;
        if (top < bottom)
            FUN_00936220();
    }
};
struct GASEnvironment
{
    int pad0[0x68 / 4];
    GFxArrayData locals;
    Interface *unk74;
    GASEnvironment *unk78;
    unsigned char unk7C;
    unsigned char pad7D[3];
    int unk80;
    RefStack stack;
    int pad90[0x48 / 4];
    Data frames;
    void FUN_009814D0(void *) throw();
    GASLocalFrame *FUN_00939360() throw();
    void FUN_00981490() throw();
    void FUN_0093A830(unsigned *, const Value *) throw();
    void FUN_0093CC30(unsigned *, Value *) throw();
    Value *FUN_00980FA0(Value *, unsigned) throw();
    Value *LocalRegisterPtr(unsigned) throw();
    bool FUN_0093D7E0(unsigned *, Value &, int, int, int, int) throw();
    void FUN_00938D10() throw();
};
__forceinline void ReadEmpty(GASEnvironment *s, unsigned *key, Value *value)
{
    value->type = 0;
    s->FUN_0093CC30(key, value);
}
__forceinline Interface *GlobalObject(GASEnvironment *names)
{
    return *(Interface **)((char *)names + 0x290);
}
__forceinline Ref *Prototype(Node *node)
{
    return node->unk14;
}
struct GASSuperObject
{
    int pad[18];
    GASSuperObject(Ref *, Interface *, FnRef *) throw();
};
struct GASArrayObject : Ref
{
    ObjectInterface object;
    int more[13];
    GASArrayObject(GASEnvironment *) throw();
    void FUN_009B67F0(int) throw();
    void FUN_009B6000(int, Value *) throw();
};
struct StringData
{
    int pad[3];
    int count;
    void FUN_009802B0() throw();
    __forceinline void Release()
    {
        --count;
        if (count == 0)
            FUN_009802B0();
    }
};
struct StringPool
{
    StringData *FUN_009804B0(const char *) throw();
};
__forceinline StringData *Intern(GASEnvironment *manager, const char *name)
{
    return ((StringPool *)((char *)manager + 0x23c))->FUN_009804B0(name);
}
struct MethodMap
{
    Node *FUN_0099B600(GASEnvironment **, StringData **) throw();
};
struct ByteCode
{
    void FUN_0093DF70(GASEnvironment *, int, int, int, int *, unsigned) throw();
};
struct Param
{
    unsigned reg;
    unsigned name;
};
struct GASAsFunctionObject
{
    virtual void v0() throw();
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual GASEnvironment *v6(Args *, GASLocalFrame **) throw();
    int pad4[0x38 / 4];
    ByteCode *unk3C;
    int unk40[3];
    int unk4C, unk50;
    Param *unk54;
    int unk58;
    int pad5C[3];
    unsigned short flags;
    unsigned char mode, registers;
    void FUN_00981B70(Args *, Ref *, const char *) throw();
};
Node *__fastcall FUN_0099AD70(Interface *) throw();
Node *__fastcall FUN_0099AD90(Interface *) throw();
__forceinline int Minimum(int a, int b)
{
    return a < b ? a : b;
}
template <class T> struct RetainedSlot
{
    T *&p;
    __forceinline RetainedSlot(T *&slot) : p(slot)
    {
        p = 0;
    }
    __forceinline ~RetainedSlot() throw()
    {
        if (p)
            ((Ref *)p)->Release();
    }
};
struct ValueTemps
{
    GASLocalFrame *held;
    Node *second;
    GPtr<GASLocalFrame> savedRef;
    unsigned saved;
    Value value1;
    Value value6;
    Value value9;
    Value value8;
    Value value5;
    FnRef fn;
    Value value10;
    Value value4;
    Value value11;
    Value value2;
    Value value7;
    Value value12;
    Value value3;
    Value value13;
};
__forceinline void SetArgumentProperty(GASEnvironment **env, GASEnvironment *names, GASArrayObject *target,
                                       GASEnvironment *s, unsigned offset, Value *value, unsigned index,
                                       const PropFlags &attributes)
{
    target->object.v12(env, (unsigned *)((char *)names + offset), s->FUN_00980FA0(value, index), attributes);
}
// Executes an ActionScript function, binding arguments and special variables,
// then restores its environment.
// FUNCTION: 0x00981B70
void GASAsFunctionObject::FUN_00981B70(Args *args, Ref *ref, const char *methodName) throw()
{

    ValueTemps temps;
    Value &value1 = temps.value1;
    Value &value6 = temps.value6;
    Value &value9 = temps.value9;
    Value &value8 = temps.value8;
    Value &value5 = temps.value5;
    FnRef &fn = temps.fn;
    Value &value10 = temps.value10;
    Value &value4 = temps.value4;
    Value &value11 = temps.value11;
    Value &value2 = temps.value2;
    Value &value7 = temps.value7;
    Value &value12 = temps.value12;
    Value &value3 = temps.value3;
    Value &value13 = temps.value13;
    GPtr<GASLocalFrame> &savedRef = temps.savedRef;
    RetainedSlot<GASLocalFrame> held(temps.held);
    GASEnvironment *s = v6(args, &savedRef.GetRawRef());
    if (s)
        s->FUN_009814D0(this);
    temps.saved = s->frames.size;
    Interface *object = args->unk8;
    struct
    {
        unsigned r;
        Interface *initial;
        Node *first;
        GASLocalFrame *frame;
    } bindings;
    RetainedSlot<GASLocalFrame> frame(bindings.frame);
    if (mode == 2 || mode == 1)
    {
        GASLocalFrame *f = s->FUN_00939360();
        if (f)
            ((Ref *)f)->AddRef();
        frame.p = f;
        ((GPtr<Ref> &)f->container.p).SetPtr(ref);
    }
    else
        s->FUN_00981490();
    RetainedSlot<Node> first(bindings.first);
    RetainedSlot<Node> second(temps.second);
    Interface *&initial = bindings.initial;
    initial = object;
    if (object)
    {
        switch (object->v2())
        {
        case 2:
        case 3:
        case 4:
        case 5: {
            Node *p = FUN_0099AD70(object);
            if (p)
                ((Ref *)p)->AddRef();
            first.p = p;
            break;
        }
        default:
            switch (object->v2())
            {
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32:
            case 33:
            case 34: {
                Node *p = FUN_0099AD90(object);
                if (p)
                    ((Ref *)p)->AddRef();
                second.p = p;
                break;
            }
            }
        }
        if (object->v17())
            object = object->unk28;
    }
    if (mode != 2)
    {
        int ver = s->unk7C;
        if (object)
        {
            value1.type = 0;
            value1.FUN_00984280(object);
            s->FUN_0093A830((unsigned *)((char *)s->unk78 + 0xE0), &value1);
            value1.Clear();
        }
        if (ver >= 6)
        {
            if (frame.p)
                frame.p->container.unk8 = (int)initial;
            else
                goto skipFrame;
        }
        if (frame.p && args->unk18 && ver >= 5)
        {
            if (s != args->unk18)
            {
                GASLocalFrame *p = (GASLocalFrame *)args->unk18->unk74;
                if (p)
                    ((Ref *)p)->AddRef();
                held.p = p;
            }
            frame.p->entry.pad[1] = (int)args->unk18;
            frame.p->entry.pad[2] = args->unk1C;
            frame.p->entry.pad[3] = args->unk20;
            {
                ((Value *)frame.p->a)[0].FUN_00983480(s->FUN_00980FA0(&value2, 0));
                value2.Clear();
            }
            {
                ((Value *)frame.p->b)[0].FUN_00983480(s->FUN_00980FA0(&value3, 1));
                value3.Clear();
            }
        }
    skipFrame:
        int n = Minimum(args->unk1C, unk58);
        int i = 0;
        for (; i < n; ++i)
        {
            Param *p = unk54 + i;
            s->FUN_0093A830(&p->name, args->FUN_00983430(i));
        }
        int count = unk58;
        for (; i < count; ++i)
        {
            value4.type = 0;
            s->FUN_0093A830(&unk54[i].name, &value4);
            value4.Clear();
        }
    }
    else
    {
        s->locals.FUN_00924320(s->locals.size + registers);
        int n = Minimum(args->unk1C, unk58);
        int i = 0;
        for (; i < n; ++i)
        {
            Param *p = unk54 + i;
            unsigned reg = p->reg;
            Value *v = args->FUN_00983430(i);
            if (!reg)
                s->FUN_0093A830(&p->name, v);
            else
                s->LocalRegisterPtr(reg)->FUN_00983480(v);
        }
        int count = unk58;
        for (; i < count; ++i)
            if (!unk54[i].reg)
            {
                value5.type = 0;
                s->FUN_0093A830(&unk54[i].name, &value5);
                value5.Clear();
            }
        GPtr<Ref> super;
        if ((flags & 0x10) || !(flags & 0x20))
        {
            GPtr<Node> proto;
            Node *prototype = initial->unk4.GetPtr();
            if (prototype)
                prototype->AddRef();
            proto.GetRawRef() = prototype;
            if (proto.GetPtr())
            {
                if (methodName)
                {
                    StringData *text = Intern(s->unk78, methodName);
                    ++text->count;
                    Node *p = ((MethodMap *)&proto.GetPtr()->object)->FUN_0099B600(&s->unk78, &text);
                    if (p)
                        ((Ref *)p)->AddRef();
                    text->Release();
                    if (p)
                    {
                        proto.SetPtr(p);
                        ((Ref *)p)->Release();
                    }
                }
                proto.GetPtr()->object.v16(&fn, &s->unk78);
                void *mem = GMemory::Alloc(0x48);
                Ref *newSuper;
                if (mem)
                {
                    ((int *)mem)[1] = 0x56471e89;
                    ((int *)mem)[2] = 0x9fe1234a;
                    newSuper = (Ref *)::new (mem) GASSuperObject(Prototype(proto.GetPtr()), object, &fn);
                }
                else
                    newSuper = 0;
                super.GetRawRef() = newSuper;
                FUN_00980BF0(&fn);
            }
        }
        unsigned &r = bindings.r;
        r = 1;
        if (flags & 1)
        {
            if (object)
                s->LocalRegisterPtr(1)->FUN_00984280(object);
            else
            {
                Value *v = s->LocalRegisterPtr(1);
                v->FUN_00983360();
                v->type = 0;
            }
            r = 2;
        }
        if (!(flags & 2))
        {
            value6.type = 0;
            if (object)
                value6.FUN_00984280(object);
            s->FUN_0093A830((unsigned *)((char *)s->unk78 + 0xe0), &value6);
            value6.Clear();
        }
        GPtr<GASArrayObject> array;
        if ((flags & 4) || !(flags & 8))
        {
            void *mem = GMemory::Alloc(0x48);
            GASArrayObject *newArray;
            if (mem)
            {
                ((int *)mem)[1] = 0x56471e89;
                ((int *)mem)[2] = 0x9fe1234a;
                newArray = ::new (mem) GASArrayObject(s);
            }
            else
                newArray = 0;
            array.GetRawRef() = newArray;
            newArray->FUN_009B67F0(args->unk1C);
            for (int j = 0; j < args->unk1C; ++j)
                array.GetPtr()->FUN_009B6000(j, args->FUN_00983430(j));
        }
        if (flags & 4)
        {
            s->LocalRegisterPtr(r)->FUN_00984200((Interface *)array.GetPtr());
            ++r;
        }
        if (!(flags & 8))
        {
            GASEnvironment **env = &s->unk78;
            {
                GASEnvironment *names = *env;
                s->FUN_0093A830((unsigned *)((char *)names + 0xfc), value7.FUN_00982B90((Interface *)array.GetPtr()));
                value7.Clear();
            }
            const PropFlags calleeFlags(7);
            SetArgumentProperty(env, *env, array.GetPtr(), s, 0x100, &value12, 0, calleeFlags);
            value12.Clear();
            const PropFlags callerFlags(7);
            SetArgumentProperty(env, *env, array.GetPtr(), s, 0x104, &value13, 1, callerFlags);
            value13.Clear();
        }
        if (flags & 0x10)
        {
            s->LocalRegisterPtr(r)->FUN_00984200((Interface *)super.GetPtr());
            ++r;
        }
        if (!(flags & 0x20))
        {
            value8.type = 0;
            value8.FUN_00984200((Interface *)super.GetPtr());
            s->FUN_0093A830((unsigned *)((char *)s->unk78 + 0xe4), &value8);
            value8.Clear();
        }
        if (flags & 0x40)
        {
            s->LocalRegisterPtr(r)->FUN_00983EA0(s->unk74->v21());
            ++r;
        }
        if (flags & 0x80)
        {
            GASEnvironment *__restrict env = s;
            value9.type = 0;
            env->FUN_0093D7E0((unsigned *)((char *)env->unk78 + 0xf0), value9, 0, 0, 0, 0);
            s->LocalRegisterPtr(r)->FUN_00983480(&value9);
            ++r;
            value9.Clear();
        }
        if (flags & 0x100)
            s->LocalRegisterPtr(r)->FUN_00984200(GlobalObject(s->unk78));
    }
    unk3C->FUN_0093DF70(s, unk4C, unk50, args->unk4, unk40, mode);
    if (initial && initial->v17() && initial->unk24.GetPtr())
    {
        initial->unk20.SetPtr(initial->unk24);
        initial->unk24.Clear();
        initial->unk4.SetPtr(initial->unk20);
    }
    if (mode != 2 || !(flags & 2))
    {
        GASEnvironment *__restrict env = s;
        value10.type = 0;
        env->FUN_0093CC30((unsigned *)((char *)env->unk78 + 0xe0), &value10);
        value10.Clear();
    }
    if (mode != 2 || !(flags & 0x20))
    {
        GASEnvironment *__restrict env = s;
        value11.type = 0;
        env->FUN_0093CC30((unsigned *)((char *)env->unk78 + 0xe4), &value11);
        value11.Clear();
    }
    if (frame.p)
        ((GASEnvironment *)frame.p)->FUN_00938D10();
    s->frames.FUN_00951840(temps.saved);
    if (mode == 2)
        s->locals.FUN_00924320(s->locals.size - registers);
    s->stack.Pop();
}

// From src/ThirdParty_Scaleform/0x0098B040_FUN_0098B040.cpp
struct ScaleformWrapper
{
    void FUN_0099ED30(int);
};
struct StringData_98B040
{
    int pad0, pad4;
    volatile LONG refs;
};
struct ImageDesc
{
    int refs;
    ScaleformWrapper *wrapper;
    int unk8;
    StringData_98B040 *str;
    int unk10;
    GFxResource *res14;
    GFxResource *res18;
};
struct Callback
{
    int pad0, pad4;
    struct VTable
    {
        void *p;
        void(__fastcall *release)(Callback *, int);
    } *vt;
};
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    GFxTextFormat &operator=(const GFxTextFormat &);
    StringData_98B040 *str10;
    StringData_98B040 *str14;
    Callback *callback;
    ImageDesc *image;
    int unk20;
    short unk24, unk26;
    char unk28, pad29;
    short unk2a;
    virtual __forceinline ~GFxTextFormat() throw()
    {
        _ReadWriteBarrier();
        ImageDesc *img = image;
        if (img && --img->refs == 0)
        {
            if (img->wrapper)
                img->wrapper->FUN_0099ED30((int)img);
            if (img->res18)
                img->res18->Release();
            if (img->res14)
                img->res14->Release();
            StringData_98B040 *p = img->str;
            if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
                GMemory::Free(p);
            GMemory::Free(img);
        }
        if (callback)
            callback->vt->release(callback, 0);
        StringData_98B040 *p = str14;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
        p = str10;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
    }
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    void FreeTabStops();
    GFxTextParagraphFormat *FUN_009A08C0(GFxTextParagraphFormat *, GFxTextParagraphFormat *);
    GFxTextParagraphFormat &operator=(const GFxTextParagraphFormat &);
    void FUN_009A0650();
    void FUN_009A0690(int count);
    void FUN_009A06C0(int *values);
    union {
        int unk10;
        int *data;
    };
    unsigned short unk14, unk16, unk18, unk1A, unk1C, pad1E;
    int unk20, unk24;
    unsigned char unk28, pad29;
    unsigned short flags2A;
    virtual ~GFxTextParagraphFormat() throw()
    {
        FreeTabStops();
    }
};
struct Layout
{
    int unk0, unk4, unk8, unkc;
    GFxTextFormat text;
    GFxTextParagraphFormat paragraph;
};
Layout *__fastcall FUN_00989B40(Layout *);
class FUN_00986080_Class
{
  public:
    Layout *data;
    unsigned unk4, unk8;
    void FUN_00986080(unsigned);
    void FUN_0098B040(unsigned);
    void FUN_0098C160(const Layout &);
    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned mode = unk8 >> 30;
        if (mode)
        {
            if ((unsigned char)(mode >> 1) & 1)
            {
                if (requested < (unk8 & 0x3fffffff))
                    return;
            }
            if (mode & 1)
                return;
        }
        static_cast<volatile unsigned &>(unk8) = unk8 & 0xc0000000;
        Layout *ptr = static_cast<Layout *volatile &>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
    __forceinline void ResizeCapacity(unsigned count)
    {
        unsigned cap = unk8 & 0x3fffffff;
        if (count == 0)
        {
            ReserveZero(count);
        }
        else if (unk4 > cap || unk4 <= (cap >> 1))
        {
            FUN_00986080((unk4 >> 2) + unk4);
        }
    }
    __forceinline void Destroy(unsigned start, unsigned end)
    {
        for (unsigned i = start; i < end; ++i)
        {
            Layout *p = data + i;
            p->paragraph.GFxTextParagraphFormat::~GFxTextParagraphFormat();
            p->text.GFxTextFormat::~GFxTextFormat();
        }
    }
};
// Resizes an array of text layout records, destroying or initializing elements.
// FUNCTION: 0x0098B040
void FUN_00986080_Class::FUN_0098B040(unsigned count)
{
    unsigned old = unk4;
    unk4 = count;
    if (count < old)
        Destroy(count, old);
    ResizeCapacity(count);
    _ReadWriteBarrier();
    if (old < count)
    {
        for (unsigned i = old; i < count; ++i)
        {
            Layout *p = data + i;
            if (p)
                FUN_00989B40(p);
        }
    }
}

// From src/ThirdParty_Scaleform/0x0098B550_FUN_0098B550.cpp
class GFxTextParagraph
{
  public:
    class TextBuffer
    {
      public:
        char pad[12];
        TextBuffer(const TextBuffer &, int *);
        void Free(int);
    };
};
class DestinationBuffer;
struct RefHolder;
struct RefVtable
{
    void(__thiscall *AddRef)(RefHolder *);
};
struct RefHolder
{
    char pad[8];
    RefVtable *vtable;
};
class List
{
  public:
    int a, b, c;
    void FUN_00988640(const List *);
    __forceinline void init(const List *src)
    {
        a = 0;
        b = 0;
        c = 0;
        FUN_00988640(src);
    }
};
class DestinationBuffer
{
  public:
    GFxTextParagraph::TextBuffer buffer;
    RefHolder *ref;
    List list;
    int unk1C;
    int unk20;
    short unk24;
    DestinationBuffer *FUN_0098B550(const DestinationBuffer *, int *);
};
// Copies the buffer and associated state, assigning a new sequence number.
// FUNCTION: 0x0098B550
DestinationBuffer *DestinationBuffer::FUN_0098B550(const DestinationBuffer *src, int *counter)
{
    buffer.GFxTextParagraph::TextBuffer::TextBuffer(src->buffer, counter);
    RefHolder *r = src->ref;
    if (r)
        r->vtable->AddRef(r);
    ref = src->ref;
    list.init(&src->list);
    unk1C = src->unk1C;
    unk24 = 0;
    int n = counter[6];
    counter[6] = n + 1;
    unk20 = n;
    return this;
}

// From src/ThirdParty_Scaleform/0x0098BC90_FUN_0098BC90.cpp
struct ParagraphFormatOps
{
    void(__thiscall *AddRef)(GFxTextParagraphFormat *);
    void(__fastcall *Release)(GFxTextParagraphFormat *, int);
};
struct FormatTable
{
    GFxTextParagraphFormat *FUN_0098B850(GFxTextParagraphFormat *);
};
struct FormatOwner
{
    char pad0[12];
    GFxTextParagraphFormat *unkC;
    char pad10[20];
    short unk24;
    void FUN_0098BC90(FormatTable *, GFxTextParagraphFormat *);
};
// Merges and interns a paragraph format, replacing the current reference.
// FUNCTION: 0x0098BC90
void FormatOwner::FUN_0098BC90(FormatTable *table, GFxTextParagraphFormat *format)
{
    GFxTextParagraphFormat *result;
    if (unkC)
    {
        int storage[11];
        result = table->FUN_0098B850(unkC->FUN_009A08C0((GFxTextParagraphFormat *)storage, format));
        ((GFxTextParagraphFormat *)storage)->GFxTextParagraphFormat::~GFxTextParagraphFormat();
    }
    else
        result = table->FUN_0098B850(format);
    if (result)
        result->AddRef();
    if (unkC)
        unkC->GRefCountBaseImpl::Release();
    unkC = result;
    ++*(volatile short *)&unk24;
    if (result)
        result->GRefCountBaseImpl::Release();
}

// From src/ThirdParty_Scaleform/0x0098C160_FUN_0098C160.cpp
// Appends a copy of an entry to the array.
// FUNCTION: 0x0098C160
void FUN_00986080_Class::FUN_0098C160(const Layout &entry)
{
    unsigned count = unk4 + 1;
    FUN_0098B040(count);
    Layout *dst = data + count - 1;
    dst->unk0 = entry.unk0;
    dst->unk4 = entry.unk4;
    dst->unk8 = entry.unk8;
    dst->unkc = entry.unkc;
    dst->text = entry.text;
    dst->paragraph = entry.paragraph;
}

// From src/ThirdParty_Scaleform/0x0098D5D0_FUN_0098D5D0.cpp
class GFxStyledText;
class GFxTextAllocator
{
  public:
    GFxStyledText *FUN_0098D5D0(int a, int b);
    void FUN_0098CBB0(GFxStyledText *value, int a, int b);
};
class GFxStyledText
{
  public:
    int pad0;
    unsigned field_0x4;
    unsigned field_0x8;
    int pad1[8];
    GFxStyledText(GFxTextAllocator *allocator) throw();
    void Clear();
    void FUN_009907F0(unsigned short *, int, int *, unsigned char, char, int);
};
GFxTextAllocator *__fastcall FUN_00989E90(void *object) throw();
// Forwards format arguments to the allocator after allocating a format.
// FUNCTION: 0x0098D5D0
GFxStyledText *GFxTextAllocator::FUN_0098D5D0(int a, int b)
{
    GFxStyledText *p = (GFxStyledText *)GMemory::Alloc(0x2c);
    if (p)
    {
        p->field_0x4 = 0x56471e89;
        p->field_0x8 = 0x9fe1234a;
        __assume(p != 0);
        p = new (p) GFxStyledText(FUN_00989E90(this));
    }
    else
    {
        p = 0;
    }
    FUN_0098CBB0(p, a, b);
    return p;
}

// From src/ThirdParty_Scaleform/0x0098D650_FUN_0098D650.cpp
struct T98C350
{
    int unk0;
    int unk4;
    void FUN_0098C350(int);
};
struct Ref_98D650
{
    T98C350 *object;
    int index;
};
struct T98D650
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14(GFxTextParagraph::TextBuffer *);
    int unk4, unk8, unkC, unk10;
    void FUN_0098D650(Ref_98D650 *, GFxTextParagraph::TextBuffer *);
};
// Clears the supplied allocation and removes a valid referenced entry.
// FUNCTION: 0x0098D650
void T98D650::FUN_0098D650(Ref_98D650 *ref, GFxTextParagraph::TextBuffer *p)
{
    vf14(p);
    p->Free(unk10);
    if (ref->object && ref->index >= 0 && ref->index < ref->object->unk4)
        ref->object->FUN_0098C350(ref->index);
}

// From src/ThirdParty_Scaleform/0x00990ED0_FUN_00990ED0.cpp
int __cdecl FUN_0091F8A0(unsigned short *);
class FUN_00990ED0_Class
{
  public:
    virtual void vf0();
    virtual void vf1(int);
    char pad4[12];
    GFxStyledText *unk10;
    char pad14[0x139];
    unsigned char unk14D : 2;
    unsigned char flag : 1;
    void FUN_00990ED0(unsigned short *, int, char, int *, int);
};
// Processes text and notifies the object of the change.
// FUNCTION: 0x00990ED0
void FUN_00990ED0_Class::FUN_00990ED0(unsigned short *text, int length, char a, int *b, int c)
{
    unk10->Clear();
    if (length == -1)
        length = FUN_0091F8A0(text);
    unk10->FUN_009907F0(text, length, b, flag, a, c);
    vf1(0x106);
}

// From src/ThirdParty_Scaleform/0x00993F00_FUN_00993F00.cpp
struct Packed
{
    unsigned flag : 31;
    unsigned high : 1;
    int unk4;
    unsigned value : 24;
    unsigned other : 8;
};
struct State_993F00
{
    int data[43];
};
struct Data_993F00
{
    int data[43];
    Data_993F00 *FUN_009922D0(const Data_993F00 *);
};
struct Format_993F00
{
    int unk0;
    unsigned unk4;
};
struct ScaleformUnknown
{
    Format_993F00 **FUN_00993D90();
};
struct GFxLineCursor
{
    void Reset();
};
struct GFxTextLineBuffer
{
    struct GlyphInserter
    {
        unsigned a, b, c, d, e;
        void ResetTo(const GlyphInserter &);
    };
};
volatile void *__fastcall FUN_00992100(volatile int *);
void __fastcall FUN_00992280(State_993F00 *);

bool __fastcall FUN_00992F70(void *);
void __fastcall FUN_00992A50(void *);
// Updates the current state and resets its associated data when needed.
// FUNCTION: 0x00993F00
bool __fastcall FUN_00993F00(char *p)
{
    do
    {
        const int &mode = *(int *)(p + 0x2e4);
        if (!(mode == 1 && (*(unsigned char *)(*(char **)p + 0x14d) & 8) && !p[0x524] &&
              (float)(*(int *)(p + 0x51c) + *(int *)(p + 0x518) + *(int *)(p + 0x8c) + *(int *)(p + 0x88)) >
                  *(float *)(p + 0x2d4) - (float)*(int *)(p + 0x90)))
        {
            if (mode != 2 || *(int *)(p + 0xb8) != *(int *)(p + 0x2ec))
                break;
        }
        if (!FUN_00992F70(p))
        {
            *(int *)(p + 0x51c) = 0;
            _ReadWriteBarrier();
            bool changed = false;
            if (*(int *)(p + 0x28c) && *(unsigned *)(p + 0x290) < *(unsigned *)(*(char **)(p + 0x28c) + 4))
            {
                GFxTextLineBuffer::GlyphInserter temp = *(GFxTextLineBuffer::GlyphInserter *)(p + 0x2ac);
                ((GFxTextLineBuffer::GlyphInserter *)(p + 0x94))->ResetTo(temp);
                ((Data_993F00 *)(p + 0x10))->FUN_009922D0((Data_993F00 *)(p + 0x228));
                p[0x524] = 0;
                changed = true;
                *(int *)(p + 0x2e0) = 0;
            }
            State_993F00 temp;
            ((Data_993F00 *)(p + 0x228))->FUN_009922D0((Data_993F00 *)FUN_00992100(temp.data));
            FUN_00992280(&temp);
            unsigned base = *(unsigned *)(*(char **)(p + 4) + 0x1c);
            unsigned n = ((unsigned *)((ScaleformUnknown *)(p + 0x10))->FUN_00993D90())[1];
            n += base;
            if (*(char **)(p + 0x10))
                *(unsigned short *)(*(char **)(p + 0x10) + 6) |= 8;
            FUN_00992A50(p);
            ((GFxLineCursor *)(p + 0x10))->Reset();
            Packed *ptr = *(Packed **)(p + 0xc);
            *(int *)(p + 0x2dc) = 0;
            unsigned char high = (unsigned char)ptr->high;
            if (high & 1)
                ptr->value = n;
            else
                *(unsigned *)((char *)ptr + 8) = n;
            if (changed)
            {
                *(int *)(p + 0x44) = 0;
            }
            else
                break;
        }
        return true;
    } while (false);
    return false;
}

// From src/ThirdParty_Scaleform/0x009966F0_FUN_009966F0.cpp
struct Entry_9966F0
{
    unsigned flags;
    int unk04;
    int unk08;
    int x;
    int unk10;
    union {
        int width;
        unsigned short smallWidth;
    };
};
struct Result_9966F0;
struct Data_9966F0
{
    Entry_9966F0 **entries;
    unsigned count;
    int pad[3];
    unsigned index;
    void FUN_009B0180(Result_9966F0 *, float);
};
struct Result_9966F0
{
    Data_9966F0 *data;
    int unk04;
    unsigned index;
    int pad0C[2];
};
struct Glyph_9966F0
{
    unsigned short unk00, advance, flags;
    unsigned short more;
};
struct Holder_9966F0;
struct Resource_9966F0
{
    void *unk00;
    void(__fastcall *release)(Holder_9966F0 *, int);
};
struct Holder_9966F0
{
    int a, b;
    Resource_9966F0 *resource;
};
void __fastcall FUN_00924950(int *);
struct FUN_00973DE0_Type
{
    Glyph_9966F0 *first, *last;
    int pad08[17];
    int *ptr;
    Holder_9966F0 *holder;
    int tail[2];
    void FUN_009725B0();
    __forceinline bool IsFinished() const
    {
        return !first || first >= last;
    }
};
struct FUN_009745D0_Type
{
    unsigned flags;
    int unk04;
    int start;
    int x;
    int unk10;
    union {
        int width;
        unsigned short smallWidth;
    };
    FUN_00973DE0_Type *FUN_009745D0(FUN_00973DE0_Type *);
};
unsigned __fastcall FUN_009AF500(Data_9966F0 *);
struct GFxTextDocView
{
    char pad00[0x2c];
    Data_9966F0 data;
    char pad44[0xb4];
    float offsetX, offsetY;
    bool ForceReformat();
    int FUN_009966F0(float, float);
};
// Finds the character index at the supplied position.
// FUNCTION: 0x009966F0
int GFxTextDocView::FUN_009966F0(float x, float y)
{
    ForceReformat();
    Data_9966F0 *d = &data;
    x -= (*(float *)((char *)d + 0x18) - *(float *)((char *)d + 0xcc));
    y -= (*(float *)((char *)d + 0x1c) - *(float *)((char *)d + 0xd0));
    unsigned height = FUN_009AF500(d);
    Result_9966F0 result;
    d->FUN_009B0180(&result, (float)height + y);
    if (result.data && result.index < result.data->count && (int)result.index >= 0)
    {
        FUN_009745D0_Type *line = (FUN_009745D0_Type *)result.data->entries[result.index];
        float start = (float)line->x;
        unsigned char isSmall = (unsigned char)((unsigned char)(line->flags >> 31) & 1);
        _ReadWriteBarrier();
        if (x >= start)
        {
            int width = isSmall ? line->smallWidth : line->width;
            if (x <= (float)width + start)
            {
                float pos = x - start;
                int advance = 0;
                FUN_00973DE0_Type iterator;
                line->FUN_009745D0(&iterator);
                int index = 0;
                for (;;)
                {
                    _ReadWriteBarrier();
                    if (iterator.IsFinished())
                        break;
                    Glyph_9966F0 *glyph = iterator.first;
                    int amount = ((unsigned char)(glyph->more >> 6) & 1) ? -(int)glyph->advance : (int)glyph->advance;
                    advance += amount;
                    if ((float)advance > pos)
                        break;
                    index += glyph->flags >> 12;
                    iterator.FUN_009725B0();
                }
                unsigned base = line->start;
                if (((unsigned char)(line->flags >> 31) & 1) && (base &= 0xffffff) == 0xffffff)
                    base = -1;
                int answer = base + index;
                if (iterator.holder)
                    iterator.holder->resource->release(iterator.holder, 0);
                if (iterator.ptr)
                    FUN_00924950(iterator.ptr);
                return answer;
            }
        }
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x0099AD00_FUN_0099AD00.cpp
class GFxTextCompositionString
{
  public:
    int unk0;
    unsigned unk4, unk8;
    GFxTextCompositionString(void *) throw();
};
// Allocates a text format and replaces the owner's existing entry.
// FUNCTION: 0x0099AD00
GFxTextCompositionString *__fastcall FUN_0099AD00(void **owner)
{
    GFxTextCompositionString *p = (GFxTextCompositionString *)GMemory::Alloc(0xcc);
    GFxTextCompositionString *result;
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        result = new (p) GFxTextCompositionString(owner);
    }
    else
        result = 0;
    if (owner[7])
    {
        void *old = owner[7];
        void **table = ((void ***)old)[2];
        ((void(__fastcall *)(void *, int))table[1])(old, 0);
    }
    owner[7] = result;
    _ReadWriteBarrier();
    return result;
}

// From src/ThirdParty_Scaleform/0x0099D700_FUN_0099D700.cpp
struct RefObj_99D700
{
    int unk0[3];
    int unkC;
    void FUN_009802B0();
    __forceinline void Release()
    {
        --unkC;
        if (unkC == 0)
            FUN_009802B0();
    }
};
struct Entry_99D700 : RefObj_99D700
{
};
Entry_99D700 *__fastcall FUN_00980310(unsigned **self, void *, const char *key, int length, unsigned flags);
struct GASValue
{
    unsigned char type;
    int pad[3];
    GASValue(int *) throw();
    void FUN_00983360() throw();
};
struct GASObject
{
    void SetMemberRaw(void *, Entry_99D700 **, GASValue *, char *);
};
struct Pair_99D700
{
    const char *name;
    int *value;
};
struct Context_99D700
{
    int pad[4];
    unsigned *unk10[0x8c];
};
__forceinline Entry_99D700 *Intern_99D700(unsigned **manager, const char *name)
{
    return ((Entry_99D700 * (__thiscall *)(unsigned **, const char *, int, unsigned))
                FUN_00980310)(manager + 0x8b, name, strlen(name), 0);
}
// Registers each named value until the terminating entry.
// FUNCTION: 0x0099D700
void __fastcall FUN_0099D700(char *self, void *, Context_99D700 **context, Pair_99D700 *entries)
{
    volatile long i = 0;
    Pair_99D700 *pair = entries;
    if (pair->name)
    {
        Context_99D700 **savedContext = context;
        char flag = 1;
        GASObject *object = (GASObject *)(self + 0x10);
        do
        {
            int storage[4];
            GASValue *value = (GASValue *)storage;
            value->GASValue::GASValue(pair->value);
            const char *name = pair->name;
            Entry_99D700 *&entry = *(Entry_99D700 **)&context;
            entry = Intern_99D700((*savedContext)->unk10, name);
            ++entry->unkC;
            object->SetMemberRaw(savedContext, &entry, value, &flag);
            entry->Release();
            if (value->type >= 5)
                value->FUN_00983360();
            long next = i + 1;
            pair = &entries[next];
            i = next;
        } while (pair->name);
    }
}

// From src/ThirdParty_Scaleform/0x009A0650_FUN_009A0650.cpp
// Clears the holder's state flags and releases its held resource.
// FUNCTION: 0x009A0650
void GFxTextParagraphFormat::FUN_009A0650()
{
    unk20 = 0;
    unk14 = 0;
    unk28 = 0;
    unk16 = 0;
    unk18 = 0;
    unk1A = 0;
    unk1C = 0;
    flags2A = (flags2A & 0xff41) | 1;
    FreeTabStops();
    flags2A &= 0xffbf;
}

// From src/ThirdParty_Scaleform/0x009A0690_FUN_009A0690.cpp
// FUNCTION: 0x009A0690
void GFxTextParagraphFormat::FUN_009A0690(int count)
{
    FreeTabStops();
    int *buffer = (int *)GMemory::Alloc(count * 4 + 4);
    data = buffer;
    *buffer = count;
}

// From src/ThirdParty_Scaleform/0x009A06C0_FUN_009A06C0.cpp
// FUNCTION: 0x009A06C0
void GFxTextParagraphFormat::FUN_009A06C0(int *values)
{
    if (values != 0)
    {
        int count = values[0];
        if (data == 0 || *data != count)
        {
            FUN_009A0690(count);
        }
        memcpy(data + 1, values + 1, count * 4);
        return;
    }
    FreeTabStops();
}
