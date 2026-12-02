// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>

struct Fesl4386Node;
struct FeslAllocator
{
    void *FUN_0041CE80(unsigned, int);
};
namespace Fesl
{
class Fesl4386FeslDateTime
{
  public:
    void *FUN_00437920(const void *);
    void FUN_00438740(Fesl4386Node *, Fesl4386Node *, Fesl4386Node *, int);
};
} // namespace Fesl
struct Fesl4386Node
{
    Fesl4386Node *next;
    Fesl4386Node *prev;
    Fesl::Fesl4386FeslDateTime value;
};
// Copies a range of linked records before the given position.

namespace Fesl
{
struct FeslDate
{
    void FeslDate_Constructor_or_Destructor();
    FeslDate *next;
    FeslDate *prev;
};
} // namespace Fesl
struct FeslContainer
{
    int pad[26];
    Fesl::FeslDate date;
    void Init();
};

struct ListNode
{
    ListNode *next;
    ListNode *prev;
};
void __fastcall FUN_00438500(ListNode *);
struct FeslFields
{
    int data[16];
    void *FUN_00424460(unsigned char *, int);
};
struct Fesl4386Class
{
    void Init();
};
void FUN_00437B40();
struct Fesl4386ClassA;
typedef void (Fesl4386ClassA::*Method)(int, int);
struct Fesl4386ClassA
{
    void FUN_00438C30(int, int);
};
struct MethodStorage
{
    int pad0[2];
    int data[4];
    MethodStorage(Method m)
    {
        memset(data, 0, sizeof(data));
        memcpy(data, &m, sizeof(m));
    }
};
struct Fesl4386Callback
{
    void (*fn)();
    void *obj;
    int data[4];
    Fesl4386Callback(void *p, Method m)
    {
        MethodStorage storage(m);
        memcpy(data, storage.data, sizeof(data));
        fn = FUN_00437B40;
        obj = p;
    }
};
struct Service2
{
    virtual void f0();
    virtual void f4();
    virtual void f8(void *, Fesl4386Callback *, int, int);
};
struct Service
{
    virtual Service2 *Get();
    virtual void f4();
    virtual void f8();
    virtual void fc();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24(FeslFields *, void *, void **, int, int, int);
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
// Resets a list, registers fields, and schedules a callback.

extern char DAT_00AE5504[];
namespace Physics
{
struct Fesl4386MemoryReadStream
{
    int unk0;
    void vfunction8(const char *);
};
} // namespace Physics
struct FixedPool
{
    int mpHead;
    Physics::Fesl4386MemoryReadStream stream;
    char *mpBufferBegin;
    char *mpBufferEnd;
    int nodeSize;
    void FUN_00421070(char *, int, int, int, int);
};
struct Params
{
    FixedPool pool;
};
struct Fesl4386Obj
{
    char pad0[0x2c];
    char buffer[0x4b0];
    Fesl4386Obj(Params *);
    Fesl4386Obj *FUN_00439420();
};
// Initializes the object using a fixed pool backed by its internal buffer.

bool FUN_00436E80();
struct FeslInterface
{
    virtual void unused();
    virtual int count();
    virtual int find(const char *);
};
struct FeslObject
{
    int pad[28];
    FeslInterface interfaceObject;
    void FUN_0043B6F0();
    int FUN_0043B950(const char *);
};
// Checks the string and queries the embedded interface, initializing it if
// necessary.

namespace Fesl
{

class Fesl4386Fesl
{
  public:
    virtual ~Fesl4386Fesl()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(int) = 0;
    virtual void vf0C(void *) = 0;
};

class Fesl4386FeslA
{
  public:
    ~Fesl4386FeslA();
};

class Fesl4386FeslB : public Fesl4386Fesl
{
  public:
    Fesl4386FeslB();
    virtual ~Fesl4386FeslB()
    {
    }
    virtual int vf04();
    virtual void *vf08(int);
    virtual void vf0C(void *);

    Fesl4386FeslA unk4;
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00438740_FUN_00438740.cpp
// FUNCTION: 0x00438740
void Fesl::Fesl4386FeslDateTime::FUN_00438740(Fesl4386Node *pos, Fesl4386Node *first, Fesl4386Node *last, int unused)
{
    for (; first != last; first = first->next)
    {
        Fesl4386Node *node = (Fesl4386Node *)((FeslAllocator *)((char *)this + 8))->FUN_0041CE80(0x78, 0);
        if (&node->value)
            node->value.FUN_00437920(&first->value);
        node->next = pos;
        node->prev = pos->prev;
        pos->prev->next = node;
        pos->prev = node;
    }
}

// From src/ThirdParty_Fesl/0x00438F80_FUN_00438F80.cpp
// Scalar deleting destructor of Fesl4386FeslB (vftable 0x00AE5664, base
// 0x00AE1A0C).
// FUNCTION: 0x00438F80 Fesl::Fesl4386FeslB::`scalar deleting destructor'
namespace Fesl
{
Fesl4386FeslB::Fesl4386FeslB()
{
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00439030_FUN_00439030.cpp
// FUNCTION: 0x00439030
void FeslContainer::Init()
{
    Fesl::FeslDate *p = &date;
    p->FeslDate_Constructor_or_Destructor();
    p->next = p;
    p->prev = p;
}

// From src/ThirdParty_Fesl/0x00439350_FUN_00439350.cpp
// FUNCTION: 0x00439350
void __fastcall FUN_00439350(char *self, void *, int arg)
{
    ListNode *list = (ListNode *)(self + 0x80);
    FUN_00438500(list);
    list->next = list;
    list->prev = list;
    int buffer[64];
    FeslFields fields;
    fields.FUN_00424460((unsigned char *)buffer, 256);
    void *p = self + 4;
    DAT_00C1D9E4->Get()->f24(&fields, self + 0x68, &p, 1, arg, 0);
    Service2 *service = DAT_00C1D9E4->Get()->Get();
    service->f8(&fields, &Fesl4386Callback(self, &Fesl4386ClassA::FUN_00438C30), 0, 10000);
    ((Fesl4386Class *)&fields)->Init();
}

// From src/ThirdParty_Fesl/0x00439420_FUN_00439420.cpp
// FUNCTION: 0x00439420
Fesl4386Obj *Fesl4386Obj::FUN_00439420()
{
    char *base = buffer;
    Params p;
    p.pool.mpHead = 0;
    p.pool.stream.vfunction8(DAT_00AE5504);
    p.pool.FUN_00421070(base, 0x4b0, 0x18, 4, 0);
    p.pool.mpBufferBegin = base;
    p.pool.mpBufferEnd = base + 0x4b0;
    p.pool.nodeSize = 0x18;
    this->Fesl4386Obj::Fesl4386Obj(&p);
    return this;
}

// From src/ThirdParty_Fesl/0x0043B950_FUN_0043B950.cpp
// FUNCTION: 0x0043B950
int FeslObject::FUN_0043B950(const char *s)
{
    if (s && *s && FUN_00436E80())
    {
        if (interfaceObject.count() <= 0)
            FUN_0043B6F0();
        return interfaceObject.find(s);
    }
    return 0;
}
