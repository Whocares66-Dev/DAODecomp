#include "gfx/GRefCount.h"
#include "GASLocalFrame.h" // verified class header (tools/adopt.py)
struct State;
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
    virtual void v12(State **, unsigned *, Value *, const PropFlags &) throw();
    virtual void v13() throw();
    virtual void v14() throw();
    virtual void v15() throw();
    virtual void v16(FnRef *, State **) throw();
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
    State *unk18;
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
struct State
{
    int pad0[0x68 / 4];
    GFxArrayData locals;
    Interface *unk74;
    State *unk78;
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
    Value *GetLocalSlot(unsigned) throw();
    bool FUN_0093D7E0(unsigned *, Value &, int, int, int, int) throw();
    void FUN_00938D10() throw();
};
__forceinline void ReadEmpty(State *s, unsigned *key, Value *value)
{
    value->type = 0;
    s->FUN_0093CC30(key, value);
}
__forceinline Interface *GlobalObject(State *names)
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
    GASArrayObject(State *) throw();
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
__forceinline StringData *Intern(State *manager, const char *name)
{
    return ((StringPool *)((char *)manager + 0x23c))->FUN_009804B0(name);
}
struct MethodMap
{
    Node *FUN_0099B600(State **, StringData **) throw();
};
struct ByteCode
{
    void FUN_0093DF70(State *, int, int, int, int *, unsigned) throw();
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
    virtual State *v6(Args *, GASLocalFrame **) throw();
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
__forceinline void SetArgumentProperty(State **env, State *names, GASArrayObject *target, State *s, unsigned offset,
                                       Value *value, unsigned index, const PropFlags &attributes)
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
    State *s = v6(args, &savedRef.GetRawRef());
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
                s->GetLocalSlot(reg)->FUN_00983480(v);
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
                s->GetLocalSlot(1)->FUN_00984280(object);
            else
            {
                Value *v = s->GetLocalSlot(1);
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
            s->GetLocalSlot(r)->FUN_00984200((Interface *)array.GetPtr());
            ++r;
        }
        if (!(flags & 8))
        {
            State **env = &s->unk78;
            {
                State *names = *env;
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
            s->GetLocalSlot(r)->FUN_00984200((Interface *)super.GetPtr());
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
            s->GetLocalSlot(r)->FUN_00983EA0(s->unk74->v21());
            ++r;
        }
        if (flags & 0x80)
        {
            State *__restrict env = s;
            value9.type = 0;
            env->FUN_0093D7E0((unsigned *)((char *)env->unk78 + 0xf0), value9, 0, 0, 0, 0);
            s->GetLocalSlot(r)->FUN_00983480(&value9);
            ++r;
            value9.Clear();
        }
        if (flags & 0x100)
            s->GetLocalSlot(r)->FUN_00984200(GlobalObject(s->unk78));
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
        State *__restrict env = s;
        value10.type = 0;
        env->FUN_0093CC30((unsigned *)((char *)env->unk78 + 0xe0), &value10);
        value10.Clear();
    }
    if (mode != 2 || !(flags & 0x20))
    {
        State *__restrict env = s;
        value11.type = 0;
        env->FUN_0093CC30((unsigned *)((char *)env->unk78 + 0xe4), &value11);
        value11.Clear();
    }
    if (frame.p)
        ((State *)frame.p)->FUN_00938D10();
    s->frames.FUN_00951840(temps.saved);
    if (mode == 2)
        s->locals.FUN_00924320(s->locals.size - registers);
    s->stack.Pop();
}
