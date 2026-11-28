#include <string.h>
#include <new>
#include "Stub.h"
class FeslTagOwner
{
};
class FeslChunkFlag
{
  public:
    FeslTagOwner *owner;
    int index;
    bool flag;
    FeslChunkFlag(FeslTagOwner *);
};
struct Achievement;
class FeslIterator
{
  public:
    FeslTagOwner *owner;
    int index;
    bool flag;
    bool FUN_004261B0(Achievement *);
};
namespace Physics
{
struct MemoryReadStream
{
    const char *vfunction8(const char *) throw();
    void SetName(const char *) throw();
    void FUN_0041CEC0(void *, int) throw();
};
} // namespace Physics
struct Elem
{
    int data[8];
};
namespace eastl
{
template <class T> struct vector
{
    T *first;
    T *last;
    T *end;
    Physics::MemoryReadStream alloc;
    int unk10;
    void FUN_00438ED0(T *, T *) throw();
    __forceinline vector() throw() : first(0), last(0), end(0)
    {
        alloc.vfunction8("EASTL vector");
        alloc.SetName("EASTL vector_map");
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
    unsigned char day, month;
    unsigned short year;
    __forceinline FeslDate(const FeslDate &r) throw()
    {
        day = r.day;
        month = r.month;
        year = r.year;
    }
    FeslDate()
    {
    }
};
struct FeslDateTime : FeslDate
{
    unsigned char hour, minute, second;
    FeslDateTime() throw();
    FeslDateTime &operator=(const FeslDateTime &) throw();
    __forceinline FeslDateTime(const FeslDateTime &r) throw() : FeslDate(r)
    {
        hour = r.hour;
        minute = r.minute;
        second = r.second;
    }
};
} // namespace Fesl
struct Text32
{
    char first;
    int rest[7];
    char *data()
    {
        return &first;
    }
};
struct Achievement
{
    Text32 name;
    int low, high, valid, unk2C, count;
    Fesl::FeslDateTime date;
    Text32 group;
};
void *__fastcall FUN_00421FB0(char *);
struct Input
{
    int pad[15];
    Text32 text;
    int a, b, c;
    Fesl::FeslDateTime date;
    char flag;
};
struct Owner
{
    eastl::vector<Elem> fields;
    Text32 text;
    int unk38;
    virtual ~Owner() throw()
    {
    }
    __forceinline Owner() throw()
    {
        text.first = 0;
        unk38 = 0;
    }
    Owner *FUN_0043C190(const Input *) throw();
};
struct Type_00AE5708 : Owner
{
    Text32 name;
    int b, c, d;
    Fesl::FeslDateTime date;
    char flag2;
    __forceinline Type_00AE5708() throw()
    {
        name.first = 0;
        b = -1;
        c = -1;
        d = 0;
        flag2 = 0;
    }
    __forceinline ~Type_00AE5708() throw()
    {
    }
};
struct FeslLookup
{
    void *FUN_00439AD0(const char *) throw();
};
struct Record
{
    int pad[4];
    FeslLookup lookup;
    char rest[83];
};
struct Node
{
    Node *next;
    Node *prev;
    Fesl::FeslDateTime date;
};
struct Allocator
{
    void *FUN_0041CE80(unsigned, int) throw();
};
struct Service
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
    virtual int *f15();
};
extern Service *DAT_00C1D9E4;
struct FeslStatusCode
{
    int value;
};
int __fastcall FUN_00437650(int *, FeslStatusCode);
struct FeslObject
{
    int pad[0x48 / 4];
    int status;
    int error;
    int pad2[0x90 / 4];
    Record *first;
    Record *last;
    int pad3[3];
    Node *list;
    int unkF8;
    Allocator alloc;
    void FUN_0043D000(void *) throw();
    void FUN_0043D0E0(Stub *, int);
};
// Processes achievement entries from a response and records their date and
// count.
// FUNCTION: 0x0043D0E0
void FeslObject::FUN_0043D0E0(Stub *response, int unused)
{
    if (!response->IsDwordSet_0x20())
    {
        FeslChunkFlag iter((FeslTagOwner *)response);
        int storage[0x60 / 4];
        Achievement &achievement = *(Achievement *)storage;
        FUN_00421FB0((char *)&achievement);
        while (((FeslIterator *)&iter)->FUN_004261B0(&achievement))
        {
            Type_00AE5708 value;
            Record *end = last;
            Input *in;
            for (Record *p = first; p != end; ++p)
            {
                in = (Input *)p->lookup.FUN_00439AD0(achievement.name.data());
                if (in)
                    goto found;
            }
            continue;
        found:
            value.FUN_0043C190(in);
            strcpy(value.name.data(), in->text.data());
            value.b = in->a;
            value.c = in->b;
            value.d = in->c;
            value.date = in->date;
            value.flag2 = in->flag;
            value.d = achievement.count;
            Node *head = list;
            Node *n = (Node *)alloc.FUN_0041CE80(0x14, 0);
            if (&n->date)
                new (&n->date) Fesl::FeslDateTime(achievement.date);
            n->next = head;
            n->prev = head->prev;
            head->prev->next = n;
            head->prev = n;
            int dateAddress = (int)list + 8;
            if (dateAddress)
                value.date = *(Fesl::FeslDateTime *)dateAddress;
            FUN_0043D000(&value);
        }
        status = 3;
    }
    else
    {
        status = 5;
        unsigned code = response->GetDword_0x20();
        int *mapper = DAT_00C1D9E4->f15();
        FeslStatusCode statusCode = {code};
        error = FUN_00437650(mapper, statusCode);
    }
}
