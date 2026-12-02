// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include <intrin.h>
#include "Fesl/FeslDateTime.h"

extern char DAT_00AE5504[];
namespace Physics
{
struct MemoryReadStream
{
    int unk0;
    void vfunction8(const char *);
};
} // namespace Physics
struct FixedPool
{
    int mpHead;
    Physics::MemoryReadStream stream;
    char *mpBufferBegin;
    char *mpBufferEnd;
    int nodeSize;
    void FUN_00421070(char *, int, int, int, int);
    __forceinline void Init(char *base)
    {
        mpHead = 0;
        stream.vfunction8(DAT_00AE5504);
        FUN_00421070(base, 0x4b0, 0x18, 4, 0);
        mpBufferBegin = base;
        nodeSize = 0x18;
        mpBufferEnd = base + 0x4b0;
    }
};
struct Params
{
    char *buf;
};
struct Lst
{
    Lst *next, *prev;
    int a, b;
    __forceinline void Init()
    {
        memset(this, 0, 16);
    }
};
struct Obj
{
    int unk0;
    union {
        Lst list;
        struct
        {
            Lst *next;
            Lst *prev;
            int a, b;
        };
    };
    int c;
    FixedPool pool;
    Obj(Params *p);
};
// Initializes a linked-list sentinel and its fixed pool of 24-byte nodes.

struct Node
{
    Node *left;
    Node *right;
    int unk08;
    int unk0C;
    unsigned key;
};
struct Iterator
{
    Node *node;
};
struct TreeLike
{
    int unk00;
    Node *sentinel;
    int unk08;
    Node *root;
    Iterator FUN_004381C0(unsigned *key);
};
// Finds the node matching the supplied key, or the sentinel.

#pragma function(memcmp)
int __cdecl memcmp(void *a, void *b, unsigned int n);
struct Range
{
    unsigned char *first;
    unsigned char *last;
};

struct FeslEntry
{
    virtual void f0();
    virtual const char *f1();
};
struct FeslNode
{
    FeslNode *next;
    FeslNode *prev;
    FeslEntry entry;
};
struct FeslList
{
    int unk0;
    FeslNode head;
    FeslEntry *FUN_00438280(const char *name);
};
// Searches the list for an entry whose virtual name matches the supplied
// string.

struct FeslRecordHeader
{
    int a, b, c, d;
};
struct FeslRecordBlock
{
    int x[8];
};
struct FeslRecord
{
    FeslRecordHeader hdr;
    Fesl::FeslDateTime date;
    int value;
    FeslRecordBlock first, second;
};
struct ListNode
{
    void *next;
    void *prev;
    FeslRecord value;
    void FUN_0041CEC0(void *, int);
};
// Destroys each date in a circular list and frees its node.

struct Index
{
    int pad;
    int **FUN_004381C0(int **, unsigned *);
};
struct FeslObject
{
    int pad;
    Index index;
    unsigned FUN_004385C0(unsigned);
};
__forceinline int *Find(Index *index, int **result, unsigned key)
{
    return *index->FUN_004381C0(result, &key);
}
// Finds a value by key, returning zero when the entry is absent.

struct Inner
{
    void FUN_0041CEC0(int *p, int n);
};
struct Entry
{
    int *data;
    int unk4;
    int *end;
    Inner inner;
};

// Lower-bound binary search over 0x88-byte records whose first two words are a
// byte range, ordered by memcmp then length, against a key range.

int __cdecl memcmp(void *a, void *b, unsigned int count);

struct Span
{
    char *first;
    char *last;
};

struct Record
{
    char *first;
    char *last;
    int pad[0x20];
};

template <class T> __forceinline const T &Min(const T &a, const T &b)
{
    return (b < a) ? b : a;
}

__forceinline int CompareRange(char *a, const int &la, char *b, const int &lb)
{
    char *bb = b;
    const int &m = Min(la, lb);
    int r = memcmp(a, bb, m);
    if (r != 0)
        return r;
    return la < lb ? -1 : (la > lb ? 1 : 0);
}

__forceinline Record *SearchRange(Record *&first, int &n, char *&b, int &lb)
{
    if (n > 0)
    {
        do
        {
            int half = n >> 1;
            Record *mid = first + half;
            char *a = mid->first;
            char *a2 = mid->last;
            int la = (int)a2 - (int)a;
            if (CompareRange(a, la, b, lb) < 0)
            {
                first = mid + 1;
                n = n - 1 - half;
            }
            else
            {
                n = half;
            }
        } while (n > 0);
    }
    return first;
}

struct FeslElement
{
    void *unk0;
    void *unk4;
    int unk8, unkC;
    void FUN_0042A250(void *, void *);
};
// Copies a range of 16-byte elements backward, skipping self-assignment.

struct FeslStorage
{
    char *begin;
    char *end;
    FeslStorage *FUN_0042A250(char *, char *);
};
// Copies storage pairs backward across a range.

struct FeslAlloc
{
    void FUN_0041CEC0(void *p, int n);
};

struct Elem
{
    char *begin;
    int pad4;
    char *cap;
    FeslAlloc a0;
    char *begin2;
    int pad14;
    char *cap2;
    FeslAlloc a1;
};

// Destroys a range of 32-byte elements, freeing their two buffers.

struct List
{
    List *next;
    List *prev;
    ~List();
};
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
};
struct FUN_004244C0_Class
{
    int data[16];
    void Init();
};

void FUN_00437B40();
void FUN_00439050();
struct Callback
{
    void (*fn)();
    void *self;
    unsigned words[4];
    __forceinline Callback(void *target, const void *method, unsigned size)
    {
        memset(words, 0, sizeof(words));
        fn = FUN_00437B40;
        self = target;
        memcpy(words, method, size);
    }
};
struct FUN_00420FF0
{
    bool Add(unsigned, Callback, unsigned);
};
struct Timer
{
    virtual void v0();
    virtual void v1();
    virtual void Add(FeslFields *, Callback *, int, int);
};
struct Context
{
    virtual Timer *v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Send(FeslFields *, void *, void **, int, int, int);
};
struct Manager
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int *v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual Context *v24();
};
struct State
{
    virtual void v0();
    virtual void v1();
    virtual int v2();
};
extern Manager *DAT_00C1D9E4;
State *FUN_0041E260();
struct ErrorMapper
{
    int FUN_00437650(int);
};
struct FUN_00439640_Class
{
    char pad0[0x24];
    int unk24;
    char pad28[0x20];
    int unk48;
    char pad4c[0x1c];
    int list[2];
    void FUN_00439640(int);
};

// Scalar deleting destructor of FeslUnknown_0043A010 (vftable 0x00AE56FC, base
// 0x00AE5558).

struct FeslTree00438600
{
    int unk0;
    int unk4;
    int unk8;
    void *root;
    void FUN_00438600(void *node);
    __forceinline ~FeslTree00438600()
    {
        FUN_00438600(root);
    }
};

struct FeslBase_00AE5558
{
    virtual ~FeslBase_00AE5558()
    {
    }
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C();
};

struct FeslUnknown_0043A010 : FeslBase_00AE5558
{
    FeslUnknown_0043A010()
    {
    }
    virtual ~FeslUnknown_0043A010()
    {
    }
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    FeslTree00438600 tree;
};

// From src/ThirdParty_Fesl/0x00438140_FUN_00438140.cpp
// FUNCTION: 0x00438140
Obj::Obj(Params *p)
{
    list.Init();
    c = 0;
    char *base = p->buf;
    pool.Init(base);
    prev = &list;
    next = &list;
    a = 0;
    *(bool *)&b = false;
    c = 0;
}

// From src/ThirdParty_Fesl/0x004381C0_FUN_004381C0.cpp
// FUNCTION: 0x004381C0
Iterator TreeLike::FUN_004381C0(unsigned *key)
{
    Node *sentinel = (Node *)((char *)this + 4);
    Node *node = root;
    Node *result = sentinel;
    if (node)
        do
        {
            if (node->key >= *key)
            {
                result = node;
                node = node->right;
            }
            else
                node = node->left;
        } while (node);
    _ReadWriteBarrier();
    Iterator out;
    if (result != sentinel && *(volatile unsigned *)key >= result->key)
        out.node = result;
    else
        out.node = sentinel;
    return out;
}

// From src/ThirdParty_Fesl/0x00438210_FUN_00438210.cpp
// FUNCTION: 0x00438210
bool FUN_00438210(const Range *a, const Range *b)
{
    unsigned char *bp = b->first;
    unsigned char *ap = a->first;
    int lenA = (int)(a->last - ap);
    int lenB = (int)(b->last - bp);
    int *len = &lenB;
    if (lenB >= lenA)
        len = &lenA;
    unsigned int result = (unsigned int)memcmp(ap, bp, *len);
    if (result == 0)
    {
        if (lenA < lenB)
            result = 0xffffffffu;
        else
            result = (unsigned int)(lenA > lenB);
    }
    return (int)result < 0;
}

// From src/ThirdParty_Fesl/0x00438280_FUN_00438280.cpp
// FUNCTION: 0x00438280
FeslEntry *FeslList::FUN_00438280(const char *name)
{
    if (!name || !*name)
        return 0;
    for (FeslNode *p = head.next; p != &head; p = p->next)
    {
        if (strcmp(name, p->entry.f1()) == 0)
            return &p->entry;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00438500_FUN_00438500.cpp
// FUNCTION: 0x00438500
void __fastcall FUN_00438500(ListNode *list)
{
    ListNode *node = (ListNode *)list->next;
    while (node != list)
    {
        ListNode *old = node;
        node = (ListNode *)node->next;
        old->value.date.Fesl::FeslDateTime::~FeslDateTime();
        ((ListNode *)((char *)list + 8))->FUN_0041CEC0(old, 0x68);
    }
}

// From src/ThirdParty_Fesl/0x004385C0_FUN_004385C0.cpp
// FUNCTION: 0x004385C0
unsigned FeslObject::FUN_004385C0(unsigned key)
{
    int *result;
    int *node = Find(&index, &result, key);
    if (node == (int *)((char *)this + 8))
        return 0;
    return *(unsigned *)((char *)node + 0x14);
}

// From src/ThirdParty_Fesl/0x00438650_FUN_00438650.cpp
// FUNCTION: 0x00438650
void __stdcall FUN_00438650(Entry *first, Entry *last)
{
    for (; first < last; first = (Entry *)((char *)first + 16))
    {
        int *p = first->data;
        int n = (int)first->end - (int)p;
        if (n > 1 && p != 0)
            first->inner.FUN_0041CEC0(p, n);
    }
}

// From src/ThirdParty_Fesl/0x004388A0_FUN_004388A0.cpp
// FUNCTION: 0x004388A0
Record *FUN_004388A0(Record *first, Record *end, Span *key)
{
    int n = end - first;
    if (n > 0)
    {
        char *b = key->first;
        int lb = key->last - b;
        return SearchRange(first, n, b, lb);
    }
    return first;
}

// From src/ThirdParty_Fesl/0x00438B20_FUN_00438B20.cpp
// FUNCTION: 0x00438B20
FeslElement *FUN_00438B20(FeslElement *first, FeslElement *last, FeslElement *dest)
{
    while (last != first)
    {
        --last;
        --dest;
        if (last != dest)
            dest->FUN_0042A250(last->unk0, last->unk4);
    }
    return dest;
}

// From src/ThirdParty_Fesl/0x00438B60_FUN_00438B60.cpp
// FUNCTION: 0x00438B60
FeslStorage *FUN_00438B60(FeslStorage *first, FeslStorage *last, FeslStorage *dest)
{
    if (last != first)
    {
        FeslStorage *d2 = (FeslStorage *)((char *)dest + 16);
        FeslStorage *s2 = (FeslStorage *)((char *)last + 16);
        do
        {
            last = (FeslStorage *)((char *)last - 32);
            dest = (FeslStorage *)((char *)dest - 32);
            s2 = (FeslStorage *)((char *)s2 - 32);
            d2 = (FeslStorage *)((char *)d2 - 32);
            if (last != dest)
                dest->FUN_0042A250(last->begin, *(char **)((char *)s2 - 12));
            if (s2 != d2)
                d2->FUN_0042A250(s2->begin, s2->end);
        } while (last != first);
    }
    return dest;
}

// From src/ThirdParty_Fesl/0x00438ED0_FUN_00438ED0.cpp
// FUNCTION: 0x00438ED0
void __stdcall FUN_00438ED0(Elem *first, Elem *last)
{
    for (; first < last; ++first)
    {
        char *p = first->begin2;
        int n = first->cap2 - p;
        if (n > 1 && p)
            first->a1.FUN_0041CEC0(p, n);
        p = first->begin;
        n = first->cap - p;
        if (n > 1 && p)
            first->a0.FUN_0041CEC0(p, n);
    }
}

// From src/ThirdParty_Fesl/0x00439640_FUN_00439640.cpp
// Initializes the list and schedules a request or error callback.
// FUNCTION: 0x00439640
void FUN_00439640_Class::FUN_00439640(int arg)
{
    List *l = (List *)list;
    l->~List();
    l->next = l;
    l->prev = l;
    if (!FUN_0041E260())
        goto error;
    if (FUN_0041E260()->v2() != 5 && FUN_0041E260()->v2() != 4)
        goto error;
    goto success;
error: {
    Timer *timer = DAT_00C1D9E4->v24()->v0();
    ErrorMapper *mapper = (ErrorMapper *)DAT_00C1D9E4->v15();
    int code = mapper->FUN_00437650(-0x2c3);
    void (*method)() = FUN_00439050;
    Callback cb(this, &method, sizeof(method));
    ((FUN_00420FF0 *)((char *)timer + 0x33d4))->Add(code, cb, 0);
    return;
}
success: {
    int buffer[64];
    FeslFields fields;
    fields.FUN_00424460((unsigned char *)buffer, 256);
    void *p = &unk24;
    DAT_00C1D9E4->v24()->Send(&fields, &unk48, &p, 1, arg, 0);
    Timer *timer = DAT_00C1D9E4->v24()->v0();
    void (*method)() = FUN_00439050;
    timer->Add(&fields, &Callback(this, &method, sizeof(method)), 0, 10000);
    ((FUN_004244C0_Class *)&fields)->Init();
}
}

// From src/ThirdParty_Fesl/0x0043A010_FUN_0043A010.cpp
// Destroys the owned tree via FUN_00438600(root), restores base vftable
// 0x00AE5558, and frees if bit 0 is set.
// FUNCTION: 0x0043A010 FeslUnknown_0043A010::`scalar deleting destructor'
FeslUnknown_0043A010 *Emit_0043A010()
{
    return new FeslUnknown_0043A010;
}
