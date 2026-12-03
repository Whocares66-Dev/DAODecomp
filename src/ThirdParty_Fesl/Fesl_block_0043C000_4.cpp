// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include <new>
#include "Fesl/AllocatorImpl.h"

// best attempt, score 0 (0 = match), neon, from a run that did not finish
// (no-result: rate limited: agy usage limit: AGY_ERROR:
// {"short_error":"RESOURCE_EXHAUSTED (code 429): Individual quota reached.
// Pleas)
namespace Physics
{
struct Fesl43C4MemoryReadStream
{
    Fesl43C4MemoryReadStream *vfunction8(const char *);
    void *FUN_0041CE80(unsigned, int);
    void FUN_0041CEC0(void *, int);
};
} // namespace Physics
extern char DAT_00C1DA14[];
struct Fesl43C4Entry
{
    char *first;
    char *last;
    char *end;
    Physics::Fesl43C4MemoryReadStream allocator;
};
struct Vector
{
    Fesl43C4Entry *first;
    Fesl43C4Entry *last;
    Fesl43C4Entry *end;
    Physics::Fesl43C4MemoryReadStream allocator;
    void FUN_0043A9E0(Fesl43C4Entry *, Fesl43C4Entry *);
    void FUN_00438650(Fesl43C4Entry *, Fesl43C4Entry *);
};
struct Fesl43C4Item
{
    char pad[0x4c];
    char name[40];
    int value;
    char pad78[12];
    char enabled;
    char tail[3];
};
struct Group
{
    char pad[0x50];
    Fesl43C4Item *first;
    Fesl43C4Item *last;
    char tail[12];
};
struct Fesl43C4Node
{
    virtual void f0();
    virtual int f1();
};
struct List
{
    virtual void f0();
    virtual void f1();
    virtual Fesl43C4Node *find(const char *);
};
struct Fesl43C4State
{
    char pad[0x50];
    List list;
    char pad54[0x8c];
    Group *first;
    Group *last;
    void FUN_0043C480(int **, int *);
};
void __fastcall FUN_0043B390(Fesl43C4State *);
// Collects enabled item names and resolves their values.

struct FeslAllocator
{
    void FUN_0041CE70(const FeslAllocator *);
    char c;
};
namespace Fesl
{
class Fesl43C4FeslDateTime
{
  public:
    Fesl43C4FeslDateTime *FUN_0043C3A0(const Fesl43C4FeslDateTime &);
    char data[0x78];
};
} // namespace Fesl
struct FeslBuffer
{
    char *begin;
    char *current;
    char *end;
    FeslAllocator alloc;
    void FUN_00433270(const char *, const char *);
};
struct FeslStringElem
{
    FeslBuffer buf;
    Fesl::Fesl43C4FeslDateTime date;
};

// Uninitialized copy of a range of string+date elements (0x88 bytes each) to
// dest.

typedef struct
{
    void FUN_0043D000(void *);
} FeslResult;
typedef struct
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
    virtual FeslResult *f3c();
} FeslInterface;
extern FeslInterface *DAT_00C1D9E4;
typedef struct
{
    char pad[0x64];
    int unk64;
    char pad68[0xc];
    char unk74;
} FeslData;
// Starts the operation when the object is ready and idle.

// From src/ThirdParty_Fesl/0x0043C480_FUN_0043C480.cpp
// FUNCTION: 0x0043C480
void Fesl43C4State::FUN_0043C480(int **out, int *count)
{
    Vector v;
    v.first = 0;
    v.last = 0;
    v.end = 0;
    v.allocator.vfunction8("EASTL vector");
    for (Group *g = first; g != last; ++g)
        for (Fesl43C4Item *i = g->first; i != g->last; ++i)
            if (i->value > 0 && i->enabled)
            {
                Physics::Fesl43C4MemoryReadStream a;
                Fesl43C4Entry s;
                Physics::Fesl43C4MemoryReadStream *t = a.vfunction8("EASTL basic_string");
                s.first = 0;
                s.last = 0;
                s.end = 0;
                s.allocator.vfunction8((const char *)t);
                char *src = i->name;
                char *e = src + strlen(src);
                unsigned n = e - src + 1;
                if (n > 1)
                {
                    s.last = (char *)s.allocator.FUN_0041CE80(n, 0);
                    s.end = s.last + n;
                }
                else
                {
                    s.last = DAT_00C1DA14;
                    s.end = DAT_00C1DA14 + 1;
                }
                s.first = s.last;
                char *dst = s.first;
                memmove(dst, src, e - src);
                s.last = dst + (e - src);
                *s.last = 0;
                if (v.last < v.end)
                {
                    Fesl43C4Entry *p = v.last++;
                    if (p)
                    {
                        p->first = 0;
                        p->last = 0;
                        p->end = 0;
                        p->allocator.vfunction8((const char *)&s.allocator);
                        char *copyEnd = s.last;
                        char *copyBegin = s.first;
                        unsigned len = copyEnd - copyBegin + 1;
                        if (len > 1)
                        {
                            p->first = (char *)p->allocator.FUN_0041CE80(len, 0);
                            p->last = p->first;
                            p->end = p->first + len;
                        }
                        else
                        {
                            p->first = DAT_00C1DA14;
                            p->last = DAT_00C1DA14;
                            p->end = DAT_00C1DA14 + 1;
                        }
                        char *dst = p->first;
                        memmove(dst, copyBegin, copyEnd - copyBegin);
                        p->last = dst + (copyEnd - copyBegin);
                        *p->last = 0;
                    }
                }
                else
                    v.FUN_0043A9E0(v.last, &s);
                if (s.end - s.first > 1 && s.first)
                    s.allocator.FUN_0041CEC0(s.first, s.end - s.first);
            }
    int nTotal = v.last - v.first;
    *count = nTotal;
    if (nTotal)
    {
        Fesl::AllocatorImpl *alloc = Fesl::Allocator::GetInstance();
        unsigned num = v.last - v.first;
        int *result = (int *)alloc->vf07_Allocate(num * sizeof(int), 2);
        Fesl43C4Entry *e = v.first;
        FUN_0043B390(this);
        int idx = 0;
        for (; e != v.last; ++e, ++idx)
        {
            const char *name = e->first;
            Fesl43C4Node *node = list.find(name);
            result[idx] = node->f1();
        }
        *out = result;
    }
    v.FUN_00438650(v.first, v.last);
    if (v.first != 0)
        v.allocator.FUN_0041CEC0(v.first, (v.end - v.first) * sizeof(Fesl43C4Entry));
}

// From src/ThirdParty_Fesl/0x0043CB70_FUN_0043CB70.cpp
// FUNCTION: 0x0043CB70
FeslStringElem **FUN_0043CB70(FeslStringElem **out, FeslStringElem *first, FeslStringElem *last, FeslStringElem *dest)
{
    *out = dest;
    for (; first != last; ++first)
    {
        FeslStringElem *p = *out;
        if (p != 0)
        {
            p->buf.begin = 0;
            p->buf.current = 0;
            p->buf.end = 0;
            p->buf.alloc.FUN_0041CE70(&first->buf.alloc);
            p->buf.FUN_00433270(first->buf.begin, first->buf.current);
            p->date.FUN_0043C3A0(first->date);
        }
        *out = *out + 1;
    }
    return out;
}

// From src/ThirdParty_Fesl/0x0043E0C0_FUN_0043E0C0.cpp
// FUNCTION: 0x0043E0C0
int __stdcall FUN_0043E0C0(FeslData *data)
{
    if (data->unk74)
    {
        if (!data->unk64)
        {
            data->unk64 = 1;
            DAT_00C1D9E4->f3c()->FUN_0043D000(data);
            return 0;
        }
        return -712;
    }
    return -710;
}
