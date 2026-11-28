#include <stddef.h>
int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct FUN_009804B0Receiver
{
    RefObj *FUN_009804B0(const char *);
};
struct ContextData
{
    char pad[0x210];
    RefObj *entries[8];
    char pad2[0xc];
    FUN_009804B0Receiver receiver;
};
__forceinline RefObj *lookup(char *base, const char *text)
{
    return ((FUN_009804B0Receiver *)(base + 0x22c))->FUN_009804B0(text);
}
struct Context
{
    ContextData *data;
};
struct Visitor
{
    virtual void unused();
    virtual void Visit(RefObj **, void *, int);
};
struct GASObject
{
    char pad[0x24];
    void **values;
    unsigned count;
    void vfunction11(Context *, Visitor *, unsigned);
};
struct GASArrayObject : GASObject
{
    void FUN_009B6390(Context *, Visitor *, unsigned);
};
// Visits populated array entries after visiting the base object.
// FUNCTION: 0x009B6390
void GASArrayObject::FUN_009B6390(Context *context, Visitor *visitor, unsigned flags)
{
    GASObject::vfunction11(context, visitor, flags);
    unsigned count = this->count;
    unsigned limit = 8;
    if (count <= 7)
        limit = count;
    unsigned i = 0;
    for (; i < limit; ++i)
    {
        if (values[i])
            visitor->Visit(&context->data->entries[i], values[i], 0);
    }
    for (; i < count; ++i)
    {
        if (values[i])
        {
            unsigned offset = i * sizeof(void *);
            char text[20];
            FUN_0090B0D0(text, 20, "%d", i);
            void **slot = (void **)((char *)values + offset);
            RefObj *ref = lookup((char *)context->data + 0x10, text);
            ++ref->refs;
            visitor->Visit(&ref, *slot, 0);
            RefObj *p = ref;
            --p->refs;
            if (p->refs == 0)
                p->FUN_009802B0();
        }
    }
}
