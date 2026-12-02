#include "GASFnCall.h" // verified class header (tools/adopt.py)

struct CallContext;
struct Interface;
struct Value;
struct Log;
struct Object;
struct Wrapper;
void __fastcall FUN_00925520(CallContext *) throw();
void __fastcall FUN_00926290(CallContext *) throw();
void __fastcall FUN_00980BA0(char *, void *, void *, unsigned char) throw();
void __fastcall FUN_00980BF0(CallContext *) throw();
void __fastcall FUN_00980CD0(Wrapper *, void *, void *, int) throw();
bool __fastcall FUN_00983070(Object *, void *, CallContext *, Interface *, Value *);
void *__fastcall FUN_0099AD70(Interface *) throw();
struct Ref
{
    int pad[3];
    int count;
};
struct Value
{
    unsigned char tag;
    Ref *ref;
    int pad[2];
    void FUN_00983360() throw();
    Value *FUN_00982CD0(Value *) throw();
    bool FUN_00983070(CallContext *, Interface *, Value *) throw();
};
struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual bool f6(CallContext *, void *, Value *) throw();
};
// A reference-counted object; the callable form is embedded at +0x6C.
struct Object : GRefCountBaseImpl
{
    int pad2[23];
    Interface iface;
};
struct CallContext
{
    Value *current;
    Value *base;
    Value *end;
    int pad[2];
    int index;
    bool FUN_009382C0(Interface *, void *, Value *) throw();
};
struct Wrapper
{
    int pad;
    Ref **ref;
    int pad2;
    ~Wrapper() throw();
    void FUN_00980CD0(void *, int) throw();
};
inline Wrapper::~Wrapper() throw()
{
    FUN_00980BF0((CallContext *)this);
}
inline GASFnCall::GASFnCall(int v, int i, int c, int count, int n) : unk04(v), unk08(i)
{
    unk0C.FUN_00980BA0(0, 0);
    unk18 = c;
    unk1C = count;
    unk20 = n;
}
inline GASFnCall::~GASFnCall()
{
    unk0C.FUN_00980BF0();
}
// Resolves a value and invokes its callable form when appropriate.

// Looks up a key in the table and returns the table and index when found.
struct Key
{
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    unsigned hash;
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
    int FUN_00935150(Key **volatile *keyRef, unsigned hash);
    FindResult FUN_00938760(Key **key);
};

struct NodeValue
{
    char pad[16];
    unsigned hash;
};
struct FUN_00980C80_owner
{
    void FUN_00980E50(const FUN_00980C80_owner &);
};
struct Entry
{
    int key;
    FUN_00980C80_owner value;
    char pad[12];
};
struct HashData
{
    int unk0;
    unsigned mask;
    int unk8;
    Entry entries[1];
};
struct HashTable
{
    HashData *data;
    int FUN_009350E0(NodeValue **key, unsigned index);
    FUN_00980C80_owner *FUN_009386A0(NodeValue **key);
};
struct FUN_00939120_owner
{
    char pad[0x274];
    HashTable table;
    bool FUN_00939120(const unsigned char *type, NodeValue **key, FUN_00980C80_owner *out);
};
// Looks up a key in the appropriate table and optionally copies its value.

struct Sub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool v4(int a);
};
struct Holder
{
    char pad[0x10];
    Sub sub;
};
struct GASSuperObject
{
    char pad[0x20];
    Holder *target;
    bool vfunction5(int a);
};

// From src/ThirdParty_Scaleform/0x00939120_FUN_00939120.cpp
// FUNCTION: 0x00939120
bool FUN_00939120_owner::FUN_00939120(const unsigned char *type, NodeValue **key, FUN_00980C80_owner *out)
{
    FUN_00980C80_owner *value;
    if (type[4] > 6)
    {
        HashData *data = table.data;
        value = 0;
        if (data)
        {
            int i = table.FUN_009350E0(key, (*key)->hash & data->mask);
            if (i >= 0)
            {
                Entry *entry = &data->entries[i];
                if (entry)
                    value = &entry->value;
            }
        }
    }
    else
    {
        value = table.FUN_009386A0(key);
    }
    if (!value)
        return false;
    if (out)
        out->FUN_00980E50(*value);
    return true;
}
