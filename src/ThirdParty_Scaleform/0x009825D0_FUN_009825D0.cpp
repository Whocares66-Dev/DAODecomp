#include <string.h>
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct GASEnv
{
    unsigned *unk0;
};
struct RefObj
{
    int unk0, unk4, unk8, unkC;
    void FUN_009802B0();
};
RefObj *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
struct State
{
    int value, unk4;
    unsigned char unk8;
    void FUN_00980BD0(int value, unsigned char flag);
};
void State::FUN_00980BD0(int value, unsigned char flag)
{
    unk8 = flag;
    this->value = value;
    unk4 = 0;
}
void __fastcall FUN_00980BF0(State *);
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
    void *FUN_00982C80(int *);
};
struct GASObject
{
    void vfunction13(GASEnv *, RefObj **, Value *, unsigned char *);
};
struct GASCFunctionObject
{
    int a, b, c;
    int pad[10];
    __forceinline void *operator new(unsigned size)
    {
        GASCFunctionObject *p = (GASCFunctionObject *)GMemory::Alloc(size);
        if (p)
        {
            p->b = 0x56471e89;
            p->c = 0x9fe1234a;
        }
        return p;
    }
    GASCFunctionObject(GASEnv *, int, int *) throw();
};
struct Pair
{
    const char *name;
    int *fn;
};
// Registers a null-terminated table of native functions on an object.
// FUNCTION: 0x009825D0
void __fastcall FUN_009825D0(char *self, void *, GASEnv *env, Pair *table, int arg)
{
    int i = 0;
    if (table[i].name)
    {
        GASEnv *environment = env;
        do
        {
            unsigned char flags = 1;
            GASCFunctionObject *obj = new GASCFunctionObject(environment, arg, table[i].fn);
            State state;
            state.FUN_00980BD0((int)obj, 0);
            Value val;
            val.FUN_00982C80((int *)&state);
            const char *name = table[i].name;
            unsigned **context = (unsigned **)((char *)environment->unk0 + 0x10);
            RefObj *entry = ((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned))
                                 FUN_00980310)((unsigned **)((char *)context + 0x22c), name, strlen(name), 0);
            ++entry->unkC;
            ((GASObject *)(self + 0x10))->vfunction13(environment, &entry, &val, &flags);
            RefObj *p = entry;
            --p->unkC;
            if (p->unkC == 0)
                p->FUN_009802B0();
            if (val.type >= 5)
                val.FUN_00983360();
            FUN_00980BF0(&state);
            ++i;
        } while (table[i].name);
    }
}
