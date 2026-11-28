#include <new>
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct Arg
{
    int unk0;
};
struct Object
{
    bool FUN_00920270(Arg *, const char *, int);
};
struct Dispatch
{
    void(__thiscall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Interface;
struct InterfaceVtable
{
    void *pad[2];
    int(__thiscall *type)(Interface *);
    void *pad2[15];
    bool(__thiscall *test)(Interface *);
};
struct Interface
{
    InterfaceVtable *vtable;
};
struct GASValue
{
    void FUN_00984200(Object *);
};
struct Input
{
    char pad[0x78];
    Arg arg;
};
struct State
{
    int unk0;
    GASValue *unk4;
    Interface *unk8;
    int pad[3];
    Input *input;
    int count;
    char *FUN_00983430(unsigned);
};

class GASMatrixObject
{
  public:
    int unk0, unk4;
    Dispatch *unk8;
    int unkC;
    Object object;
    GASMatrixObject(Input *) throw();
};
__forceinline GASMatrixObject *retain(Interface *iface)
{
    GASMatrixObject *p = iface ? (GASMatrixObject *)((char *)iface - 16) : 0;
    if (p)
        p->unk8->addref((Object *)p);
    return p;
}
// Creates or reuses a matrix object and assigns supplied components.
// FUNCTION: 0x009C61F0
void FUN_009C61F0(State *state)
{
    GASMatrixObject *matrix;
    if (state->unk8 && state->unk8->vtable->type(state->unk8) == 15 && !state->unk8->vtable->test(state->unk8))
    {
        matrix = retain(state->unk8);
    }
    else
    {
        GASMatrixObject *allocated = (GASMatrixObject *)GMemory::Alloc(0x30);
        if (allocated)
        {
            allocated->unk4 = 0x56471e89;
            allocated->unk8 = (Dispatch *)0x9fe1234a;
            allocated = new (allocated) GASMatrixObject(state->input);
        }
        else
            allocated = 0;
        matrix = allocated;
    }
    state->unk4->FUN_00984200((Object *)matrix);
    if (state->count > 0)
    {
        Arg *arg = &state->input->arg;
        Object *obj = &matrix->object;
        obj->FUN_00920270(arg, "a", (int)state->FUN_00983430(0));
        if (state->count > 1)
        {
            obj->FUN_00920270(arg, "b", (int)state->FUN_00983430(1));
            if (state->count > 2)
            {
                obj->FUN_00920270(arg, "c", (int)state->FUN_00983430(2));
                if (state->count > 3)
                {
                    obj->FUN_00920270(arg, "d", (int)state->FUN_00983430(3));
                    if (state->count > 4)
                    {
                        obj->FUN_00920270(arg, "tx", (int)state->FUN_00983430(4));
                        if (state->count > 5)
                        {
                            obj->FUN_00920270(arg, "ty", (int)state->FUN_00983430(5));
                        }
                    }
                }
            }
        }
    }
    if (matrix)
        matrix->unk8->release((Object *)matrix, 0);
}
