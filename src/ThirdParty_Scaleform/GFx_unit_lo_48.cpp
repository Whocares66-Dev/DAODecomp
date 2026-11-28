#include <new>
#include "GASEnvironment.h" // verified class header (tools/adopt.py)

// Candidate for 0x0099C960 FUN_0099C960. Check: python tools/daocheck.py <this
// file>

// Looks up the key's hash in this table's bucket mask; returns {table, index},
// or {0, 0} when not found.
struct Key
{
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int hash;
    void FUN_009808A0();
};
struct Buckets
{
    int unk0;
    unsigned mask;
};
struct FindResult
{
    void *table;
    int index;
};

struct Table
{
    Buckets *buckets;
    int FUN_0099BAE0(Key **volatile *keyRef, unsigned hash);
    FindResult Find(Key **key);
};

// From src/ThirdParty_Scaleform/0x0099C960_FUN_0099C960.cpp
// FUNCTION: 0x0099C960
FindResult Table::Find(Key **volatile key)
{
    FindResult r;
    Key **k = key;
    Key *obj = *k;
    if (obj->unk8 == 0 ? (key = k, true) : (key = k, false))
    {
        obj->FUN_009808A0();
    }
    Buckets *b = buckets;
    if (b != 0)
    {
        unsigned hash = (*k)->hash;
        hash &= b->mask;
        int idx = FUN_0099BAE0(&key, hash);
        if (idx >= 0)
        {
            r.table = this;
            r.index = idx;
            return r;
        }
    }
    r.table = 0;
    r.index = 0;
    return r;
}

void *__stdcall FUN_00419220(unsigned);
struct RefObj
{
    int pad[3];
    int refs;
    void FUN_009802B0();
};
struct GASObject;
struct GASValue : Value
{
    void FUN_00983480(const Value *);
    __forceinline double &Number()
    {
        return *(double *)(pad + 3);
    }
    __forceinline unsigned char &Boolean()
    {
        return *(unsigned char *)(pad + 3);
    }
    __forceinline RefObj *&Reference()
    {
        return *(RefObj **)(pad + 3);
    }
    __forceinline bool IsNumber() const
    {
        return type == 3 || type == 4;
    }
    bool FUN_00982F20(GASEnvironment *);
    double FUN_00983A20(GASEnvironment *);
    int *FUN_00983980(int *, GASEnvironment *, int) const;
    void FUN_00984200(GASObject *);
};
struct FUN_00980D20
{
    void Run(int **, int *);
};
struct GASRefVTable
{
    void(__thiscall *AddRef)(GASObject *);
    void(__fastcall *Release)(GASObject *, int);
};
struct GASObject
{
    int pad;
    int unk4;
    GASRefVTable *unk8;
    int padC;
    FUN_00980D20 unk10;
    int pad14[7];
    GASObject(GASEnvironment *) throw();
};
struct Args
{
    int pad;
    GASValue *result;
    char *object;
    int padC[3];
    GASEnvironment *env;
    int count;
    GASValue *FUN_00983430(unsigned);
};
void __fastcall FUN_00980BF0(void *);
GASValue *__fastcall FUN_00933A40(GASEnvironment *, void *, void *, int);
// Converts the first argument to a value, or constructs an object as fallback.
// From src/ThirdParty_Scaleform/0x0099CDA0_FUN_0099CDA0.cpp
// FUNCTION: 0x0099CDA0
void FUN_0099CDA0(Args *s)
{
    Args *self = s;
    struct
    {
        int state[3];
        int out[4], number[4], boolean[4], string[4];
    } locals;
    GASValue &out = *(GASValue *)locals.out;
    if (self->count >= 1)
    {
        GASValue *v = self->FUN_00983430(0);
        out.type = 0;
        if (v->IsNumber())
        {
            GASValue &tmp = *(GASValue *)locals.number;
            tmp.Number() = v->FUN_00983A20(self->env);
            tmp.type = 3;
            out.FUN_00983480(&tmp);
            if (tmp.type >= 5)
                tmp.FUN_00983360();
        }
        else if (v->type == 2)
        {
            GASValue &tmp = *(GASValue *)locals.boolean;
            tmp.Boolean() = v->FUN_00982F20(self->env);
            tmp.type = 2;
            out.FUN_00983480(&tmp);
            if (tmp.type >= 5)
                tmp.FUN_00983360();
        }
        else if (v->type == 5)
        {
            RefObj *converted;
            int *convertedPtr = v->FUN_00983980((int *)&converted, self->env, -1);
            GASValue &tmp = *(GASValue *)locals.string;
            tmp.type = 5;
            RefObj *ref = *(RefObj **)convertedPtr;
            tmp.Reference() = ref;
            ++ref->refs;
            out.FUN_00983480(&tmp);
            if (tmp.type >= 5)
                tmp.FUN_00983360();
            ref = converted;
            --ref->refs;
            if (ref->refs == 0)
                ref->FUN_009802B0();
        }
        else if (v->type == 6 || v->type == 7)
            out.FUN_00983480(v);
        if (out.type)
        {
            self->result->FUN_00983480(&out);
            if (out.type >= 5)
                out.FUN_00983360();
            return;
        }
    }
    GASObject *obj;
    if (self->object)
    {
        obj = (GASObject *)(self->object - 16);
        if (obj)
            obj->unk8->AddRef(obj);
    }
    else
    {
        GASObject *created = (GASObject *)FUN_00419220(0x30);
        if (created)
        {
            created->unk4 = 0x56471e89;
            created->unk8 = (GASRefVTable *)0x9fe1234a;
            created = new (created) GASObject(self->env);
        }
        else
            created = 0;
        obj = created;
    }
    ((GASValue * (__thiscall *)(GASEnvironment *, void *, int)) FUN_00933A40)(self->env, locals.state, 1);
    obj->unk10.Run((int **)&self->env->unk78, locals.state);
    self->result->FUN_00984200(obj);
    FUN_00980BF0(locals.state);
    if (obj)
        obj->unk8->Release(obj, 0);
}
