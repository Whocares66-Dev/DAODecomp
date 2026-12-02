#include <string.h>
namespace Fesl
{
struct FeslDateTime
{
    int x[2];
    FeslDateTime &operator=(const FeslDateTime &);
};
} // namespace Fesl
struct FeslStorage
{
    FeslStorage *FUN_0042A250(char *first, char *last);
};
struct Input;
struct Fesl43C6Owner
{
    Fesl43C6Owner *FUN_0043C190(const Input *other);
};
__forceinline void copyFields(char *output, const char *input)
{
    ((Fesl43C6Owner *)output)->FUN_0043C190((const Input *)input);
    strcpy(output + 0x3c, input + 0x3c);
    *(int *)(output + 0x5c) = *(const int *)(input + 0x5c);
    *(int *)(output + 0x60) = *(const int *)(input + 0x60);
    *(int *)(output + 0x64) = *(const int *)(input + 0x64);
    *(Fesl::FeslDateTime *)(output + 0x68) = *(const Fesl::FeslDateTime *)(input + 0x68);
    *(output + 0x74) = *(input + 0x74);
}

// Constructor of a Fesl object holding an EASTL list; registers itself with the
// Fesl context.
struct FeslContext
{
    void FUN_0042E390(int object);
};
struct Fesl43C6Inner
{
    virtual FeslContext *GetContext();
};
struct Outer
{
    virtual Fesl43C6Inner *GetInner();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual Fesl43C6Inner *Get();
};
namespace Physics
{
class Fesl43C6MemoryReadStream
{
  public:
    void vfunction8(const void *p);
};
} // namespace Physics
extern Outer *DAT_00C1D9E4;

struct ListNode
{
    ListNode *next;
    ListNode *prev;
    Physics::Fesl43C6MemoryReadStream s;
    __forceinline ListNode()
    {
        memset(this, 0, 8);
        s.vfunction8("EASTL list");
        next = this;
        prev = this;
    }
};

struct Base1
{
    virtual void a();
};
struct Base2
{
    virtual void b();
};

struct Fesl43C6Obj : Base1
{
    bool unk4;
    char pad5[0x1f];
    Base2 second;
    ListNode list;
    Fesl43C6Obj();
};

static __forceinline FeslContext *Ctx()
{
    Fesl43C6Inner *q = DAT_00C1D9E4->Get();
    return q ? q->GetContext() : 0;
}

// From src/ThirdParty_Fesl/0x0043CBE0_FUN_0043CBE0.cpp
// Copies a range of Fesl records to the destination.
// FUNCTION: 0x0043CBE0
char *FUN_0043CBE0(char *first, char *last, char *dest)
{
    if (first != last)
    {
        char *output = dest + 0x10;
        char *text = first + 0x4c;
        do
        {
            if (first != dest)
                ((FeslStorage *)dest)->FUN_0042A250(*(char **)first, *(char **)(text - 0x48));
            copyFields(output, text - 0x3c);
            dest += 0x88;
            first += 0x88;
            output += 0x88;
            text += 0x88;
        } while (first != last);
    }
    return dest;
}

// From src/ThirdParty_Fesl/0x0043CDA0_FUN_0043CDA0.cpp
// FUNCTION: 0x0043CDA0
Fesl43C6Obj::Fesl43C6Obj()
{
    if (Ctx())
    {
        Ctx()->FUN_0042E390((int)this);
    }
    unk4 = false;
}
