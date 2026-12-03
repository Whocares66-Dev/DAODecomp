// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
struct Fesl4389Node
{
    Fesl4389Node *next;
    int unk4;
    int unk8;
};
struct Fesl4389Container
{
    int unk0;
    Fesl4389Node *head;
    int *Get(int index);
};

struct ListNode
{
    ListNode *next;
    ListNode *prev;
};
void __fastcall FUN_00438500(ListNode *);

struct FeslContainer
{
    int pad[32];
    ListNode list;
    void Init();
};

#include <string.h>

namespace Physics
{
struct Fesl4389MemoryReadStream
{
    const char *vfunction8(const char *);
};
} // namespace Physics

struct Span
{
    char *first;
    char *last;
};

struct Fesl4389Record
{
    char *first;
    char *last;
    char pad[0x80];
};

void __stdcall FUN_0041CEC0(void *, int);
bool FUN_00438210(const Span *, const Fesl4389Record *);
Fesl4389Record *FUN_004388A0(Fesl4389Record *, Fesl4389Record *, Span *, unsigned char);

struct FeslBuffer
{
    char *first;
    char *last;
    char *end;
    Physics::Fesl4389MemoryReadStream alloc;
    void FUN_00433270(const char *, const char *);
};

struct RecordRange
{
    Fesl4389Record *first;
    Fesl4389Record *second;
    __forceinline RecordRange(Fesl4389Record *a, Fesl4389Record *b) : first(a), second(b)
    {
    }
};

__forceinline Fesl4389Record *FindRange(Fesl4389Record *const &first, Fesl4389Record *end, Span *const &key,
                                        const unsigned char &flag)
{
    Fesl4389Record *it = FUN_004388A0(first, end, key, flag);
    RecordRange range(it, it);
    if (it != end && !FUN_00438210(key, it))
        range.second = it + 1;
    return range.first != range.second ? range.first : end;
}

struct FeslLookup
{
    char pad[0x40];
    Fesl4389Record *first;
    Fesl4389Record *end;
    char pad48[8];
    unsigned char flag;
    void *FUN_00439AD0(const char *);
};

// Looks up an entry by name (+4), then a sub-entry by name (+0x24), and returns
// its flag at +0x74.
struct FeslEntry
{
    char pad[0x74];
    bool flag74;
};
struct FeslGroup
{
    FeslEntry *FUN_00439AD0(const char *name);
};
struct FeslRegistry
{
    FeslGroup *FUN_00439C00(const char *name);
};
struct FeslProvider
{
    virtual void v0()
    {
    }
    virtual void v1()
    {
    }
    virtual void v2()
    {
    }
    virtual void v3()
    {
    }
    virtual void v4()
    {
    }
    virtual void v5()
    {
    }
    virtual void v6()
    {
    }
    virtual void v7()
    {
    }
    virtual void v8()
    {
    }
    virtual void v9()
    {
    }
    virtual void v10()
    {
    }
    virtual void v11()
    {
    }
    virtual void v12()
    {
    }
    virtual void v13()
    {
    }
    virtual void v14()
    {
    }
    virtual FeslRegistry *GetRegistry();
};
extern FeslProvider *DAT_00C1D9E4;

struct FeslKey
{
    char pad0[4];
    char name1[0x20];
    char name2[0x20];
    bool FUN_0043A090();
};

// From src/ThirdParty_Fesl/0x00438D40_FUN_00438D40.cpp
// Returns the indexed list element payload, or null when out of range.
// FUNCTION: 0x00438D40
int *Fesl4389Container::Get(int index)
{
    int n = index;
    if (n < 0)
        return 0;
    Fesl4389Node *p = head;
    Fesl4389Node *end = reinterpret_cast<Fesl4389Node *>(reinterpret_cast<char *>(this) + 4);
    unsigned count = 0;
    if (p != end)
    {
        do
        {
            p = p->next;
            ++count;
        } while (p != end);
        if ((unsigned)n < count)
        {
            p = end->next;
            if (n <= 0)
                return &p->unk8;
            int i = n;
            do
            {
                --i;
                p = p->next;
            } while (i != 0);
            return &p->unk8;
        }
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00439330_FUN_00439330.cpp
// FUNCTION: 0x00439330
void FeslContainer::Init()
{
    ListNode *p = &list;
    FUN_00438500(p);
    p->next = p;
    p->prev = p;
}

// From src/ThirdParty_Fesl/0x00439AD0_FUN_00439AD0.cpp
// Looks up a string key in an ordered collection of records and returns its
// payload.
// FUNCTION: 0x00439AD0
void *FeslLookup::FUN_00439AD0(const char *key)
{
    Physics::Fesl4389MemoryReadStream alloc;
    const char *name = alloc.vfunction8("EASTL basic_string");
    FeslBuffer str;
    str.first = 0;
    str.last = 0;
    str.end = 0;
    str.alloc.vfunction8(name);
    str.FUN_00433270(key, key + strlen(key));

    Fesl4389Record *result = FindRange(first, end, (Span *)&str, flag);
    if (result == end)
    {
        if (str.end - str.first > 1 && str.first)
            ((void(__thiscall *)(Physics::Fesl4389MemoryReadStream *, void *, int))FUN_0041CEC0)(&str.alloc, str.first,
                                                                                                 str.end - str.first);
        return 0;
    }

    void *ret = (char *)result + 0x10;
    if (str.end - str.first > 1 && str.first)
        ((void(__thiscall *)(Physics::Fesl4389MemoryReadStream *, void *, int))FUN_0041CEC0)(&str.alloc, str.first,
                                                                                             str.end - str.first);
    return ret;
}

// From src/ThirdParty_Fesl/0x0043A090_FUN_0043A090.cpp
// FUNCTION: 0x0043A090
bool FeslKey::FUN_0043A090()
{
    FeslRegistry *r = DAT_00C1D9E4->GetRegistry();
    FeslGroup *g = r->FUN_00439C00(name1);
    if (g)
    {
        FeslEntry *e = g->FUN_00439AD0(name2);
        if (e)
            return e->flag74;
    }
    return false;
}
