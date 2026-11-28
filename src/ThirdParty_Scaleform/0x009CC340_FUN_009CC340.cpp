// best attempt, score 4 (0 = match), openai:gpt-6.1-terra: 19 checks; best
// score 4: only register choices differ at +0x52 (edx vs eax) and +0x90 (eax vs
// ecx). Direct temporary &GASValue() plus do/while and scoped array pointer
// matched structure; context local did not affect registers.
#include <new>
namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct State;
void __fastcall FUN_00980BF0(State *);
struct GASValue
{
    void *unk0;
    void *unk4;
    unsigned char unk8;
    GASValue *FUN_00983020(GASValue *, unsigned) throw();
    __forceinline GASValue() throw()
    {
    }
    __forceinline ~GASValue() throw()
    {
        FUN_00980BF0((State *)this);
    }
};
#pragma pack(push, 4)
struct Value
{
    unsigned char type;
    char pad[3];
    double number;
    int unkC;
    void FUN_00983360();
    double FUN_00983A20(void *);
    void FUN_00983480(const Value *);
};
#pragma pack(pop)
struct GFxArrayData
{
    Value *data;
    unsigned size;
    unsigned capacity;
    void FUN_00924320(unsigned);
};
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct ScaleformThing;
struct ScaleformObject
{
    unsigned Add(ScaleformThing *);
};
struct Source;
struct Params;
struct Context;
struct FUN_009CBE80_Class
{
    int pad0[8];
    GFxArrayData array;
    int unk2C;
    float unk30;
    int unk34;
    FUN_0097B320_t *unk38;
    unsigned char unk3C, unk3D;
    char pad3E[2];
    FUN_009CBE80_Class(GASValue *, Source *) throw();
    static void *operator new(unsigned n) throw()
    {
        return GMemory::Alloc(n);
    }
};
struct ScaleformThing
{
    void Update(ScaleformObject *);
};
struct Source
{
    int pad[30];
};
struct Dispatch
{
    void *slots[21];
    void *(__thiscall *get)(void *);
};
struct Object
{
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
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void *get();
};
struct Context
{
    int pad[29];
    Object *object;
    Source source;
    __forceinline Source *GetSource()
    {
        return &source;
    }
};
struct Params
{
    int pad0;
    Value *result;
    int pad8[4];
    Context *context;
    int count;
    Value *FUN_00983430(unsigned) throw();
};
void *__fastcall FUN_0097DC20(void *);
ScaleformObject *__fastcall FUN_00930D10(Context *);
__forceinline GASValue *extract(Params *p, const GASValue &tmp, unsigned flags) throw()
{
    return ((GASValue *)p->FUN_00983430(0))->FUN_00983020((GASValue *)&tmp, flags);
}
// Creates and registers a timed object using the supplied arguments.
// FUNCTION: 0x009CC340
void FUN_009CC340(Params *p)
{
    Value *result = p->result;
    result->FUN_00983360();
    result->type = 0;
    if (p->count >= 2)
    {
        Value *arg = p->FUN_00983430(0);
        if (arg->type == 8 || arg->type == 11)
        {
            FUN_009CBE80_Class *object = new FUN_009CBE80_Class(
                ((GASValue *)p->FUN_00983430(0))->FUN_00983020(&GASValue(), (unsigned)p->context),
                p->context->GetSource());
            Context *context = p->context;
            Object *dispatch = context->object;
            if (dispatch)
            {
                FUN_0097B320_t *pair = (FUN_0097B320_t *)FUN_0097DC20(dispatch->get());
                if (pair)
                    ++pair->refs;
                FUN_0097B320_t *old = object->unk38;
                if (old && --old->refs <= 0)
                {
                    old->ReleasePair();
                    GMemory::Free(old);
                }
                object->unk38 = pair;
            }
            object->unk2C = (int)p->FUN_00983430(1)->FUN_00983A20(p->context);
            object->unk3D = 1;
            int i = 2;
            if (i < p->count)
            {
                GFxArrayData *arr = &object->array;
                do
                {
                    Value *v = p->FUN_00983430(i);
                    unsigned n = arr->size + 1;
                    arr->FUN_00924320(n);
                    arr->data[n - 1].FUN_00983480(v);
                    ++i;
                } while (i < p->count);
            }
            ScaleformObject *so = FUN_00930D10(p->context);
            int id = so->Add((ScaleformThing *)object);
            Value *out = p->result;
            if (out->type >= 5)
                out->FUN_00983360();
            out->type = 3;
            out->number = (double)id;
            ((ScaleformThing *)object)->Update(so);
        }
    }
}
