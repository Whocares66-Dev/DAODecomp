#include <string.h>
#include <windows.h>
#include "Fesl/FeslDateTime.h"

struct Callback;
struct __single_inheritance FUN_0043E110_Class;
typedef void (FUN_0043E110_Class::*Method)(int, int);
void FUN_00437B40(Callback *, int, int);

struct MethodBinding
{
    FUN_0043E110_Class *object;
    Method method;

    __forceinline MethodBinding(FUN_0043E110_Class *target, Method member)
    {
        method = member;
        object = target;
    }
};

struct Callback
{
    void (*invoke)(Callback *, int, int);
    struct
    {
        FUN_0043E110_Class *object;
        unsigned methodWords[4];
    } storage;

    __forceinline Callback(FUN_0043E110_Class *target, Method method) : invoke(FUN_00437B40)
    {
        memset(storage.methodWords, 0, sizeof(storage.methodWords));
        MethodBinding binding(target, method);
        memcpy(&storage, &binding, sizeof(binding));
    }
};

struct FUN_00420FF0
{
    bool Add(int status, Callback callback, unsigned context);
};

struct FUN_00438420_Class
{
    char pad0[0x33d4];
    FUN_00420FF0 callbacks;
    void FUN_00438420(int status, FUN_0043E110_Class *target, Method method, unsigned context);
};

// Registers a status and a bound two-argument callback with the callback list.

struct Node
{
    Node *child;
    Node *next;
};
void __stdcall FUN_0041CEC0(Node *p, unsigned count);
struct Range
{
    int pad;
    Node *begin;
    Node *end;
    unsigned count;
    void Clear(Node *, unsigned);
};
struct FUN_00438600_context
{
    int pad0[6];
    Node *head;
    Range range;
    void FUN_00438600(Node *node);
};
void __thiscall Range::Clear(Node *p, unsigned count)
{
    FUN_0041CEC0(p, count);
}

// Fills a range of 16-byte FeslBuffer entries from a source range; *out is the
// write cursor.
namespace Physics
{
class MemoryReadStream
{
  public:
    void vfunction8(const void *p);
};
} // namespace Physics

struct FeslBuffer
{
    int unk0;
    int unk4;
    int unk8;
    Physics::MemoryReadStream stream;
    void FUN_00433270(const char *first, const char *last);
};

struct FeslSource
{
    const char *first;
    const char *last;
    int unk8;
    int unk12;
};

class FeslStorage
{
  public:
    char *first;
    char *last;
    int unk08;
    int unk0C;
    FeslStorage *FUN_0042A250(char *, char *);
};
struct FeslEntry
{
    FeslStorage first, second;
};
// Copies pairs of storage ranges into the destination.

struct FeslContext
{
    void FUN_0042E390(int);
};
struct Service
{
    virtual FeslContext *Get();
};
struct Manager
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual Service *Get();
};
extern Manager *DAT_00C1D9E4;
class List
{
  public:
    int data[3];
    ~List() throw();
};
struct BaseA
{
    virtual ~BaseA() throw()
    {
    }
    int pad[21];
};
struct BaseB
{
    virtual ~BaseB() throw()
    {
    }
};
struct BaseC : BaseB
{
    List list;
    virtual ~BaseC() throw()
    {
    }
};
struct Derived : BaseA
{
    Fesl::FeslDateTime date;
    BaseC member;
    virtual ~Derived() throw();
};
// Unregisters the object and destroys its embedded list and date.

// A list of FeslRecord nodes (header: sentinel pointers and allocator); the
// assignment is 0x00438E60.
struct FeslRecordList
{
    int data[4];
    FeslRecordList &operator=(const FeslRecordList &);
};
typedef struct
{
    int unk0;
    char a[32], b[32], c[32];
    int unk64;
    int v68, v6c, v70, v74, v78, unk7c;
    FeslRecordList records;
} Record;
// Copies the record fields and its record list.

struct Arg
{
    void *p;
    __forceinline Arg(void *v) : p(v)
    {
    }
    __forceinline Arg(const Arg &a) : p(a.p)
    {
    }
};
struct Obj
{
    int pad;
    void *unk4;
    void FUN_0043AED0(void *param);
};
extern void (*PTR_FUN_00BF1E00)();
extern void FUN_004395A0();
extern void FUN_004372D0();
extern void FUN_0043A630(Arg, Arg, void (*)());
// Updates the callback while processing the field at offset 4.

// Element of a list node: 0x78 bytes, destroyed through FUN_00438FB0 (ecx = the
// element).
struct FeslValue
{
    int pad[0x1e];
    void FUN_00438FB0();
};

struct FeslNode;
struct FeslIter
{
    FeslNode *_Ptr;
};
struct FeslNode
{
    FeslNode *_Next;  // +0
    FeslNode *_Prev;  // +4
    FeslValue _Myval; // +8
};

// The list's allocator sits at +8 of the list; it frees a node with (node,
// 0x80). Thiscall: ecx = the allocator, two stack arguments, ret 8.
struct FeslAlloc
{
    void FUN_0041CEC0(void *p, int unused);
};

struct FeslList
{
    FeslNode *_Myhead; // +0
    unsigned _Mysize;  // +4
    FeslAlloc _Alval;  // +8
    FeslIter erase(FeslIter first, FeslIter last);
};

struct FeslInterface
{
    virtual void vf0();
    virtual int vf4();
    virtual int vf8();
};
struct FeslObject
{
    char pad0[0x70];
    FeslInterface unk70;
    void FUN_0043B6F0();
};
FeslInterface *FUN_0041E260();

// Returns the embedded interface when the service is in an eligible state.

// Find-or-insert: looks the key up with FUN_004387F0; if it is found returns
// (node, false), otherwise inserts through FUN_0043B260 and returns (new node,
// true). Returns the pair via a hidden buffer.

struct Range;
struct FUN_00438690_Obj;

struct Pair
{
    FUN_00438690_Obj *first;
    bool second;
};

struct FUN_0043B260_Obj
{
    FUN_00438690_Obj *FUN_0043B260(FUN_00438690_Obj *pos, const Range *param);
};

bool FUN_00438210(const Range *a, const Range *b);
FUN_00438690_Obj *FUN_004387F0(FUN_00438690_Obj *head, FUN_00438690_Obj *end, const Range *key, unsigned char flag);

struct FUN_0043BFD0_Obj
{
    FUN_00438690_Obj *head; // +0
    FUN_00438690_Obj *end;  // +4
    char pad8[8];
    unsigned char flag10; // +0x10

    Pair FUN_0043BFD0(const Range *key);
};

// From src/ThirdParty_Fesl/0x00438420_FUN_00438420.cpp
// FUNCTION: 0x00438420
void FUN_00438420_Class::FUN_00438420(int status, FUN_0043E110_Class *target, Method method, unsigned context)
{
    callbacks.Add(status, Callback(target, method), context);
}

// From src/ThirdParty_Fesl/0x00438600_FUN_00438600.cpp
// FUNCTION: 0x00438600
void FUN_00438600_context::FUN_00438600(Node *param_1)
{
    while (param_1 != 0)
    {
        FUN_00438600(param_1->child);
        Node *next = param_1->next;
        if (param_1 < range.begin || param_1 >= range.end)
        {
            range.Clear(param_1, range.count);
            param_1 = next;
        }
        else
        {
            param_1->child = head;
            head = param_1;
            param_1 = next;
        }
    }
}

// From src/ThirdParty_Fesl/0x00438AC0_FUN_00438AC0.cpp
// FUNCTION: 0x00438AC0
FeslBuffer **FUN_00438AC0(FeslBuffer **out, const FeslSource *first, const FeslSource *last, FeslBuffer *value)
{
    *out = value;
    for (const FeslSource *e = first; e != last; ++e)
    {
        FeslBuffer *b = *out;
        if (b != 0)
        {
            b->unk0 = 0;
            b->unk4 = 0;
            b->unk8 = 0;
            b->stream.vfunction8(&e->unk12);
            b->FUN_00433270(e->first, e->last);
        }
        *out = *out + 1;
    }
    return out;
}

// From src/ThirdParty_Fesl/0x00438BD0_FUN_00438BD0.cpp
// FUNCTION: 0x00438BD0
FeslEntry *FUN_00438BD0(FeslEntry *first, FeslEntry *last, FeslEntry *dest)
{
    if (first != last)
    {
        FeslStorage *dst2 = &dest->second;
        FeslStorage *src2 = &first->second;
        do
        {
            if (&first->first != &dest->first)
                dest->first.FUN_0042A250(first->first.first, (src2 - 1)->last);
            if (src2 != dst2)
                dst2->FUN_0042A250(src2->first, src2->last);
            ++first;
            ++dest;
            dst2 += 2;
            src2 += 2;
        } while (first != last);
    }
    return dest;
}

// From src/ThirdParty_Fesl/0x00438FB0_FUN_00438FB0.cpp
// FUNCTION: 0x00438FB0
Derived::~Derived() throw()
{
    Service *s = DAT_00C1D9E4->Get();
    if (s && s->Get())
    {
        Service *s2 = DAT_00C1D9E4->Get();
        FeslContext *c = s2 ? s2->Get() : 0;
        c->FUN_0042E390((int)this);
    }
}

// From src/ThirdParty_Fesl/0x00439EF0_FUN_00439EF0.cpp
// FUNCTION: 0x00439EF0
Record *__fastcall FUN_00439EF0(Record *self, void *, const Record *other)
{
    for (int i = 0; i < 32; ++i)
        self->a[i] = other->a[i];
    for (int i = 0; i < 32; ++i)
        self->b[i] = other->b[i];
    for (int i = 0; i < 32; ++i)
        self->c[i] = other->c[i];
    self->v68 = other->v68;
    self->v6c = other->v6c;
    self->v70 = other->v70;
    self->v74 = other->v74;
    self->v78 = other->v78;
    self->records = other->records;
    return self;
}

// From src/ThirdParty_Fesl/0x0043AED0_FUN_0043AED0.cpp
// FUNCTION: 0x0043AED0
void Obj::FUN_0043AED0(void *param)
{
    if (param)
        PTR_FUN_00BF1E00 = (void (*)())param;
    FUN_0043A630(Arg(unk4), Arg(&unk4), FUN_004395A0);
    PTR_FUN_00BF1E00 = FUN_004372D0;
}

// From src/ThirdParty_Fesl/0x0043B340_FUN_0043B340.cpp
// FUNCTION: 0x0043B340
FeslIter FeslList::erase(FeslIter first, FeslIter last)
{
    while (first._Ptr != last._Ptr)
    {
        FeslNode *next = first._Ptr->_Next;
        FeslNode *p = next->_Prev;
        p->_Prev->_Next = p->_Next;
        p->_Next->_Prev = p->_Prev;
        p->_Myval.FUN_00438FB0();
        _Alval.FUN_0041CEC0(p, 0x80);
        first._Ptr = next;
    }
    return last;
}

// From src/ThirdParty_Fesl/0x0043B8F0_FUN_0043B8F0.cpp
// FUNCTION: 0x0043B8F0
FeslInterface *__fastcall FUN_0043B8F0(FeslObject *self)
{
    if (!FUN_0041E260())
        goto fail;
    if (FUN_0041E260()->vf8() == 5)
        goto success;
    if (FUN_0041E260()->vf8() != 4)
    {
    fail:
        return 0;
    }
success:
    if (self->unk70.vf4() <= 0)
        self->FUN_0043B6F0();
    return &self->unk70;
}

// From src/ThirdParty_Fesl/0x0043BFD0_FUN_0043BFD0.cpp
// FUNCTION: 0x0043BFD0
Pair FUN_0043BFD0_Obj::FUN_0043BFD0(const Range *key)
{
    Pair r;
    FUN_00438690_Obj *last = end;
    FUN_00438690_Obj *node = FUN_004387F0(head, last, key, flag10);
    if (node != last)
    {
        if (!FUN_00438210(key, reinterpret_cast<const Range *>(node)))
        {
            r.first = node;
            r.second = false;
            return r;
        }
    }
    r.first = reinterpret_cast<FUN_0043B260_Obj *>(this)->FUN_0043B260(node, key);
    r.second = true;
    return r;
}
