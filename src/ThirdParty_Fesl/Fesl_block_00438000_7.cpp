// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/FeslDate.h"
#include <EASTL/allocator.h>

struct Fesl4387Node
{
    Fesl4387Node *next;
    Fesl4387Node *prev;
    char pad[16];
    Fesl::FeslDate date;
};
// A list of 0x68-byte nodes: sentinel links, then the allocator at +8.
struct Fesl4387List
{
    Fesl4387Node *next;
    Fesl4387Node *prev;
    eastl::allocator allocator;
    int **FUN_004387A0(int **, int *, int *);
};

namespace Fesl
{

class Fesl4387Fesl
{
  public:
    virtual ~Fesl4387Fesl()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(int) = 0;
    virtual void vf0C(void *) = 0;
};

class Fesl4387FeslA
{
  public:
    ~Fesl4387FeslA();
};

class Fesl4387FeslB : public Fesl4387Fesl
{
  public:
    explicit Fesl4387FeslB(int);
    virtual ~Fesl4387FeslB()
    {
    }
    virtual int vf04();
    virtual void *vf08(int);
    virtual void vf0C(void *);

    Fesl4387FeslA unk4;
};
} // namespace Fesl

struct Fesl4387Entry
{
    int data[34];
};
struct Fesl4387Result
{
    char pad[0x40];
    Fesl4387Entry *first;
    Fesl4387Entry *last;
};
struct Service
{
    Fesl4387Result *FUN_00439C00(void *);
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
    virtual Service *f3c();
};
struct Fesl4387Object
{
    int pad0;
    char unk04[0x74];
    int unk78;
};

// From src/ThirdParty_Fesl/0x004387A0_FUN_004387A0.cpp
// Removes nodes in a range and frees their associated entries.
// FUNCTION: 0x004387A0
int **Fesl4387List::FUN_004387A0(int **out, int *first, int *last)
{
    if (first != last)
    {
        do
        {
            int *next = (int *)*first;
            Fesl4387Node *node = (Fesl4387Node *)next[1];
            node->prev->next = node->next;
            node->next->prev = node->prev;
            node->date.Fesl::FeslDate::~FeslDate();
            allocator.deallocate(node, 0x68);
            first = next;
        } while (first != last);
    }
    *out = last;
    return out;
}

// From src/ThirdParty_Fesl/0x00439280_FUN_00439280.cpp
// Scalar deleting destructor of Fesl4387FeslB (vftable 0x00AE5674, base
// 0x00AE1A0C).
// FUNCTION: 0x00439280 Fesl::Fesl4387FeslB::`scalar deleting destructor'
namespace Fesl
{
Fesl4387FeslB::Fesl4387FeslB(int)
{
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x0043A470_FUN_0043A470.cpp
// Selects an entry when the index is within the retrieved range.
// FUNCTION: 0x0043A470
void __fastcall FUN_0043A470(Fesl4387Object *self, void *, int index)
{
    Service *service = reinterpret_cast<Manager *>(DAT_00C1D9E4)->f3c();
    Fesl4387Result *result = service->FUN_00439C00(self->unk04);
    if (index >= 0 && index < result->last - result->first)
        self->unk78 = index;
}
