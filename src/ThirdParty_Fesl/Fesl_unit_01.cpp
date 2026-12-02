struct FeslU01Callback
{
    virtual void f0();
    virtual void f1();
    virtual void f2(int, int *);
};
struct Operation
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(void *, int);
};
struct FeslU01Context
{
    char pad[0x33c0];
    FeslU01Callback *callback;
};
typedef struct
{
    char pad[0xf0];
    Operation *operation;
    FeslU01Context *context;
    int unkF8;
    void *unkFC;
    short unk100;
    void FUN_0041E3B0(int, void *);
} FeslObject;
// Starts an operation or reports an error when its argument is null.
// From src/ThirdParty_Fesl/0x0041E3B0_FUN_0041E3B0.cpp
// FUNCTION: 0x0041E3B0
void FeslObject::FUN_0041E3B0(int value, void *arg)
{
    if (arg)
    {
        context->callback->f2(2, 0);
        unk100 = value;
        unkFC = arg;
        operation->f4(&unkF8, 0);
    }
    else
    {
        int error = -0xcb;
        context->callback->f2(0, &error);
    }
}

#include <string.h>
struct TagFieldOwner
{
    char pad[0x20];
    int unk20;
};
struct TelemApiRef;
struct TelemApi;
namespace DirtySDK
{
int TelemApiControl(TelemApi *, int, int, void *);
int TelemApiAuthorize(TelemApiRef *, char *);
int TelemApiStart(TelemApi *);
int TelemApiStatus(TelemApi *, int, void *, int);
} // namespace DirtySDK
struct Interface
{
    virtual void vf0();
    virtual void vf4(int, int, char *);
    char pad4[8];
    TelemApi *unkC;
    int unk10, unk14, unk18;
    void FUN_004236F0(TagFieldOwner *, int);
};
void __fastcall FUN_0041E6A0(Interface *);
struct OwnerArg
{
    TagFieldOwner *owner;
};
void *__fastcall FUN_00421D40(char *, OwnerArg);
struct Buffer256
{
    int v[64];
};
struct Buffer1024
{
    int v[256];
};
// Authorizes and starts telemetry, then selects the local control mode.
// From src/ThirdParty_Fesl/0x004236F0_FUN_004236F0.cpp
// FUNCTION: 0x004236F0
void Interface::FUN_004236F0(TagFieldOwner *owner, int unused)
{
    int local;

    struct
    {
        Buffer256 grant;
        Buffer1024 list1, list2;
    } lists;
    if (owner->unk20)
    {
        unk14 = owner->unk20;
        unk10 = 4;
        return;
    }
    OwnerArg arg = {owner};
    FUN_00421D40((char *)&lists.grant, arg);
    DirtySDK::TelemApiControl(unkC, 0x6364626c, 0, &lists.list2);
    if (DirtySDK::TelemApiAuthorize((TelemApiRef *)unkC, (char *)&lists.grant) == 0 &&
        DirtySDK::TelemApiStart(unkC) > 0)
    {
        unk10 = 3;
        DirtySDK::TelemApiStatus(unkC, 0x6c6f636c, &local, 4);
        if (strstr((char *)&lists.list2, (char *)&local))
        {
            unk18 = 0;
            DirtySDK::TelemApiControl(unkC, 0x68616c74, 1, 0);
        }
        else if (strstr((char *)&lists.list1, (char *)&local))
        {
            unk18 = 1;
            DirtySDK::TelemApiControl(unkC, 0x68616c74, 0, 0);
        }
        else
        {
            unk18 = 2;
            DirtySDK::TelemApiControl(unkC, 0x68616c74, 0, 0);
        }
        vf4(0x48445752, 0x434e5452, (char *)&local);
        FUN_0041E6A0(this);
        return;
    }
    unk14 = 99;
    unk10 = 4;
}

struct FeslU01Entry
{
    char pad0[4];
    int unk04;
    char pad08[0x48];
    unsigned unk50;
    char pad54[8];
};
class FeslContext
{
  public:
    char pad0[0x1c];
    unsigned unk1C;
    char pad20[0xc];
    FeslU01Entry *unk2C;
    FeslU01Entry *unk30;
    void FUN_00429F00(FeslU01Entry *, int);
    void FUN_0042A010(unsigned);
};
// Processes expired entries and records the earliest remaining deadline.
// From src/ThirdParty_Fesl/0x0042A010_FUN_0042A010.cpp
// FUNCTION: 0x0042A010
void FeslContext::FUN_0042A010(unsigned now)
{
    bool clean = true;
    unsigned earliest = 0;
    unsigned count = unk30 - unk2C;
    if (count)
    {
        for (unsigned i = 0; i != count; ++i)
        {

            FeslU01Entry *entry = (FeslU01Entry *)((char *)unk2C + i * sizeof(FeslU01Entry));
            if (entry->unk04)
            {
                unsigned deadline = entry->unk50;
                if (now >= deadline)
                {
                    FUN_00429F00(entry, -102);
                    clean = false;
                }
                else
                {
                    if (!earliest || earliest > deadline)
                        earliest = deadline;
                }
            }
        }
        if (!clean)
            return;
    }
    unk1C = earliest;
}

struct FeslU01Type
{
    int data[16];
    FeslU01Type();
};
struct FeslU01Class
{
    void Init();
};
struct FeslU01State
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct FeslU01Sink
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *);
};
struct Service
{
    virtual FeslU01Sink *f0();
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
    virtual void f11();
    virtual void f12();
    virtual void f13(void *, int, int, int);
};
struct Manager
{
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
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual Service *f24();
};
FeslU01State *FUN_0041E260();
extern Manager *DAT_00C1D9E4;
// Sends a constructed request through the Fesl service when its state permits.
// From src/ThirdParty_Fesl/0x004377D0_FUN_004377D0.cpp
// FUNCTION: 0x004377D0
void __stdcall FUN_004377D0(int a, int b, int c)
{
    int buffer[16];
    if (FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4))
    {
        ((FeslU01Type *)buffer)->FeslU01Type::FeslU01Type();
        DAT_00C1D9E4->f24()->f13(buffer, a, b, c);
        DAT_00C1D9E4->f24()->f0()->f3(buffer);
        ((FeslU01Class *)buffer)->Init();
    }
}

struct Iterator
{
    int *p;
    Iterator(int *q) : p(q)
    {
    }
    Iterator(const Iterator &q) : p(q.p)
    {
    }
};
void FUN_004395E0();
void FUN_0043A770(Iterator, Iterator, void (*)());
extern void (*DAT_00BF1E08)();
void FUN_004373A0();
static struct
{
    int pad;
    int unk4;
    // Sorts the entries using the supplied comparator and resets the callback.
    // From src/ThirdParty_Fesl/0x0043AF10_FUN_0043AF10.cpp
    // FUNCTION: 0x0043AF10
    void FUN_0043AF10(void *p)
    {
        if (p)
            DAT_00BF1E08 = (void (*)())p;
        FUN_0043A770(Iterator((int *)unk4), Iterator(&unk4), FUN_004395E0);
        DAT_00BF1E08 = FUN_004373A0;
    }
} object;
void force_emit(void *p)
{
    object.FUN_0043AF10(p);
}

#include <string.h>

namespace Physics
{
struct FeslU01MemoryReadStream
{
    void vfunction8(const char *) throw();
};
} // namespace Physics

struct FeslAllocator
{
    Physics::FeslU01MemoryReadStream storage;
    int unk4;

    void set_name(const char *) throw();
    void FUN_0041CEC0(void *, int);
};

namespace eastl
{
template <class T> struct vector
{
    T *first;
    T *last;
    T *end;
    FeslAllocator alloc;

    void FUN_00438ED0(T *, T *);

    __forceinline vector() throw() : first(0), last(0), end(0)
    {
        alloc.storage.vfunction8("EASTL vector");
        alloc.set_name("EASTL vector_map");
    }

    __forceinline ~vector() throw()
    {
        FUN_00438ED0(first, last);
        if (first)
            alloc.FUN_0041CEC0(first, (end - first) * sizeof(T));
    }
};
} // namespace eastl

namespace Fesl
{
struct FeslDate
{
    virtual ~FeslDate() throw()
    {
    }
    int pad4[2];
};

struct FeslDateTime : FeslDate
{
    FeslDateTime() throw();
};
} // namespace Fesl

struct Elem
{
    char data[32];
};

struct Text32
{
    char first;
    unsigned storage[7];

    __forceinline void assign(const char *src)
    {
        if (!src)
            first = 0;
        else
            strncpy(reinterpret_cast<char *>(this), src, sizeof(*this));
    }
};

// The two vftables identify the base and derived record types.
struct FeslU01TypeA
{
    eastl::vector<Elem> fields;
    Text32 text;
    int unk38;

    __forceinline FeslU01TypeA() throw()
    {
        text.first = 0;
        unk38 = 0;
    }
    __forceinline virtual ~FeslU01TypeA() throw()
    {
    }
};

struct FeslU01TypeB : FeslU01TypeA
{
    Text32 name;
    int unk5C, unk60, unk64;
    Fesl::FeslDateTime date;
    bool valid;

    __forceinline FeslU01TypeB() throw()
    {
        name.first = 0;
        unk5C = -1;
        unk60 = -1;
        unk64 = 0;
        valid = false;
    }
    __forceinline ~FeslU01TypeB() throw()
    {
    }
};

struct FeslU01Input
{
    char name[32];
    char text[32];
    int value;
};

struct FeslU01Obj
{
    char pad0[0x38];
    int unk38, unk3C;
    unsigned positiveCount, totalCount;
    int unk48, unk4C;

    void FUN_00441330(const FeslU01TypeB &) throw();
    int FUN_00437650(int) throw();
    int FUN_004419B0(const FeslU01Input *, unsigned);
};

// Validates both strings in each record, counts positive values, and inserts
// the records.
// From src/ThirdParty_Fesl/0x004419B0_FUN_004419B0.cpp
// FUNCTION: 0x004419B0
int FeslU01Obj::FUN_004419B0(const FeslU01Input *input, unsigned count)
{
    positiveCount = 0;
    totalCount = count;
    for (unsigned i = 0; i < count; ++i)
    {
        FeslU01TypeB record;
        const char *name = input[i].name;
        const char *text = input[i].text;
        if (!input[i].name[0])
        {
            unk38 = -720;
            unk4C = -720;
            unk48 = 5;
            return -720;
        }
        record.name.assign(name);
        record.valid = true;
        if (!input[i].text[0])
        {
            unk4C = FUN_00437650(-720);
            unk48 = 5;
            return -720;
        }
        record.text.assign(text);
        record.unk5C = input[i].value;
        if (record.unk5C > 0)
            ++positiveCount;
        FUN_00441330(record);
    }
    return 0;
}

extern int DAT_00AE5858;
void *__stdcall FUN_0041CE80(unsigned, int);
// The shared allocator ignores ECX, but this call site supplies its context.
typedef void *(__thiscall *AllocateCall)(void *, unsigned, int);
struct FeslU01Node
{
    FeslU01Node *left, *right, *parent;
    char color;
    char pad[3];
    int vtable, unk14, unk18, unk1C, unk20, unk24;
};
struct FeslTree
{
    char pad[24];
    FeslU01Node *FUN_00442E20(FeslU01Node *, FeslU01Node *);
    FeslU01Node *FUN_00442EE0(FeslU01Node *, FeslU01Node *);
};
// Copies a tree branch and links its nodes to their new parents.
// From src/ThirdParty_Fesl/0x00442EE0_FUN_00442EE0.cpp
// FUNCTION: 0x00442EE0
FeslU01Node *FeslTree::FUN_00442EE0(FeslU01Node *src, FeslU01Node *parent)
{
    FeslU01Node *root = FUN_00442E20(src, parent);
    if (src->left)
        root->left = FUN_00442EE0(src->left, root);
    FeslU01Node *p = src->right;
    FeslU01Node *prev = root;
    if (p)
    {
        do
        {
            FeslU01Node *n = (FeslU01Node *)reinterpret_cast<AllocateCall>(FUN_0041CE80)((char *)this + 0x18, 0x28, 0);
            int *value = &n->vtable;
            if (value)
            {
                value[0] = (int)&DAT_00AE5858;
                value[2] = p->unk18;
                value[3] = p->unk1C;
                value[4] = p->unk20;
                value[5] = p->unk24;
            }
            n->left = 0;
            n->right = 0;
            n->parent = prev;
            n->color = p->color;
            prev->right = n;
            if (p->left)
                n->left = FUN_00442EE0(p->left, n);
            p = p->right;
            prev = n;
        } while (p);
    }
    return root;
}

extern int DAT_00AE16D4;
extern int DAT_00C1DA18;

// From src/ThirdParty_Fesl/0x00AD5350_FUN_00AD5350.cpp
// FUNCTION: 0x00AD5350
void FUN_00AD5350()
{
    DAT_00C1DA18 = (int)&DAT_00AE16D4;
}
