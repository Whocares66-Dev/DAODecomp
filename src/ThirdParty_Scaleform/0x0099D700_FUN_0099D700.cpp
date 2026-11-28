#include <string.h>
struct RefObj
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
struct Entry : RefObj
{
};
Entry *__fastcall FUN_00980310(unsigned **self, void *, const char *key, int length, unsigned flags);
struct GASValue
{
    unsigned char type;
    int pad[3];
    GASValue(int *) throw();
    void FUN_00983360() throw();
};
struct GASObject
{
    void vfunction13(void *, Entry **, GASValue *, char *);
};
struct Pair
{
    const char *name;
    int *value;
};
struct Context
{
    int pad[4];
    unsigned *unk10[0x8c];
};
__forceinline Entry *Intern(unsigned **manager, const char *name)
{
    return ((Entry * (__thiscall *)(unsigned **, const char *, int, unsigned)) FUN_00980310)(manager + 0x8b, name,
                                                                                             strlen(name), 0);
}
// Registers each named value until the terminating entry.
// FUNCTION: 0x0099D700
void __fastcall FUN_0099D700(char *self, void *, Context **context, Pair *entries)
{
    volatile long i = 0;
    Pair *pair = entries;
    if (pair->name)
    {
        Context **savedContext = context;
        char flag = 1;
        GASObject *object = (GASObject *)(self + 0x10);
        do
        {
            int storage[4];
            GASValue *value = (GASValue *)storage;
            value->GASValue::GASValue(pair->value);
            const char *name = pair->name;
            Entry *&entry = *(Entry **)&context;
            entry = Intern((*savedContext)->unk10, name);
            ++entry->unkC;
            object->vfunction13(savedContext, &entry, value, &flag);
            entry->Release();
            if (value->type >= 5)
                value->FUN_00983360();
            long next = i + 1;
            pair = &entries[next];
            i = next;
        } while (pair->name);
    }
}
