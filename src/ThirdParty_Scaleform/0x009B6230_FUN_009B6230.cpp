struct Value
{
    unsigned char type;
    char pad[3];
    int data;
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
void __fastcall FUN_00983480(Value *, void *, const Value *);
void __fastcall FUN_009808A0(int *);
struct GASStringNode
{
    const char *text;
    void *manager;
    GASStringNode *lower;
};
struct GASString
{
    GASStringNode *node;
};
int FUN_009B5DE0(const GASString *);
struct GASContext
{
    char pad[0x238];
    GASString unk238;
};
struct GASValueContext
{
    GASContext *context;
    unsigned char type;
};
class GASObject
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual bool f11(GASValueContext *, GASString *, Value *);
    virtual void f12();
    virtual void f13();
    virtual bool vfunction14(GASValueContext *, GASString *, Value *);
    char pad[0x20];
    Value **unk24;
    unsigned int unk28;
};
class GASArrayObject : public GASObject
{
  public:
    bool vfunction14(GASValueContext *, GASString *, Value *);
    __forceinline bool GetNamed(GASValueContext *context, GASString *name, Value *result)
    {
        GASString *key = &context->context->unk238;
        bool equal;
        if (context->type > 6)
            equal = key->node == name->node;
        else
        {
            if (!name->node->lower)
                FUN_009808A0((int *)name->node);
            equal = key->node->lower == name->node->lower;
        }
        if (equal && (unk28 > 0 || !f11(context, name, 0)))
        {
            unsigned int n = unk28;
            if (result->type >= 5)
                result->FUN_00983360();
            result->data = n;
            result->type = 4;
            return true;
        }
        return GASObject::vfunction14(context, name, result);
    }
};
// Retrieves an array element or delegates a property lookup.
// FUNCTION: 0x009B6230
bool GASArrayObject::vfunction14(GASValueContext *context, GASString *name, Value *result)
{
    int index = FUN_009B5DE0(name);
    if (index >= 0)
    {
        if (index < (int)unk28 && unk24[index])
            result->FUN_00983480(unk24[index]);
        else
        {
            result->FUN_00983360();
            result->type = 0;
        }
        return true;
    }
    return GetNamed(context, name, result);
}
