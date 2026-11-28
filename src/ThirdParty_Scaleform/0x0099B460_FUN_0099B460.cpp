#include "GASEnvironment.h" // verified class header (tools/adopt.py)
struct RefObj
{
    const char *text;
    int a, b, refs;
    void FUN_009802B0();
};
struct GASString
{
    RefObj *p;
    void release()
    {
        RefObj *obj = p;
        --obj->refs;
        int *refs = &obj->refs;
        if (*refs == 0)
            obj->FUN_009802B0();
    }
};
struct GASValue
{
    unsigned char type;
    int pad[2];
    GASValue *FUN_00983020(GASValue *, unsigned);
    int *FUN_00983980(int *, GASEnvironment *, int) const;
};
struct FUN_00939080_T
{
    bool FUN_00939080(void *, GASString *);
    bool FUN_009396F0(const unsigned char *, const GASString &, const GASValue &);
};
struct RegisterClassArgs
{
    char pad[4];
    Value *result;
    char pad8[0x10];
    GASEnvironment *env;
    int count;
    GASValue *FUN_00983430(unsigned);
};
void __cdecl FUN_009333D0(GASEnvironment *, const char *, ...);
GASValue *__fastcall FUN_00983430(RegisterClassArgs *, void *, unsigned);
void __fastcall FUN_00980BF0(GASValue *);
__forceinline bool IsFunction(unsigned char type)
{
    if (type == 8)
        return true;
    if (type == 11)
        return true;
    return false;
}
__forceinline unsigned char *GetContext(GASEnvironment *env)
{
    return (unsigned char *)&env->unk78;
}
// Registers or removes a class by name after validating its arguments.
// FUNCTION: 0x0099B460
void FUN_0099B460(RegisterClassArgs *state)
{
    RegisterClassArgs *self = state;
    Value *result = self->result;
    result->FUN_00983360();
    result->type = 2;
    result->pad[3] = 0;
    if (self->count < 2)
    {
        FUN_009333D0(self->env, "Error: Too few parameters for Object.registerClass (%d)", self->count);
        return;
    }
    FUN_00939080_T *table = ((FUN_00939080_T *)self->env->unk78);
    GASString name;
    self->FUN_00983430(0)->FUN_00983980((int *)&name, self->env, -1);
    unsigned char type = self->FUN_00983430(1)->type;
    if (IsFunction(type))
    {
        GASValue value;
        self->FUN_00983430(1)->FUN_00983020(&value, (unsigned)self->env);
        bool ok = table->FUN_009396F0(GetContext(self->env), name, value);
        Value *r = self->result;
        r->FUN_00983360();
        r->type = 2;
        r->pad[3] = ok;
        FUN_00980BF0(&value);
    }
    else if (self->FUN_00983430(1)->type == 1)
    {
        bool ok = table->FUN_00939080(GetContext(self->env), &name);
        Value *r = self->result;
        r->FUN_00983360();
        r->type = 2;
        r->pad[3] = ok;
    }
    else
    {
        GASString second;
        self->FUN_00983430(1)->FUN_00983980((int *)&second, self->env, -1);
        FUN_009333D0(self->env,
                     "Error: Second parameter of Object.registerClass(%s, %s) "
                     "should be function or null\n",
                     name.p->text, second.p->text);
        second.release();
    }
    name.release();
}
