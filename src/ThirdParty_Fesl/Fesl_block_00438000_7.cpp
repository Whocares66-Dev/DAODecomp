// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
namespace Fesl
{
class FeslDate
{
  public:
    virtual ~FeslDate()
    {
    }

    int **FUN_004387A0(int **, int *, int *);
};
} // namespace Fesl
void __stdcall FUN_0041CEC0(void *, int);
struct Node
{
    Node *next;
    Node *prev;
    char pad[16];
    Fesl::FeslDate date;
};

namespace Fesl
{

class FeslUnknown_00422490
{
  public:
    virtual ~FeslUnknown_00422490()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(int) = 0;
    virtual void vf0C(void *) = 0;
};

class FeslUnknown_00438500
{
  public:
    ~FeslUnknown_00438500();
};

class FeslUnknown_00439280 : public FeslUnknown_00422490
{
  public:
    explicit FeslUnknown_00439280(int);
    virtual ~FeslUnknown_00439280()
    {
    }
    virtual int vf04();
    virtual void *vf08(int);
    virtual void vf0C(void *);

    FeslUnknown_00438500 unk4;
};
} // namespace Fesl

struct Entry
{
    int data[34];
};
struct Result
{
    char pad[0x40];
    Entry *first;
    Entry *last;
};
struct Service
{
    Result *FUN_00439C00(void *);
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
extern Manager *DAT_00C1D9E4;
struct Object
{
    int pad0;
    char unk04[0x74];
    int unk78;
};

// From src/ThirdParty_Fesl/0x004387A0_FUN_004387A0.cpp
// Removes nodes in a range and frees their associated entries.
// FUNCTION: 0x004387A0
int **Fesl::FeslDate::FUN_004387A0(int **out, int *first, int *last)
{
    if (first != last)
    {
        FeslDate *allocator = (FeslDate *)((char *)this + 8);
        do
        {
            int *next = (int *)*first;
            Node *node = (Node *)next[1];
            node->prev->next = node->next;
            node->next->prev = node->prev;
            node->date.FeslDate::~FeslDate();
            ((void(__thiscall *)(FeslDate *, void *, int))FUN_0041CEC0)(allocator, node, 0x68);
            first = next;
        } while (first != last);
    }
    *out = last;
    return out;
}

// From src/ThirdParty_Fesl/0x00439280_FUN_00439280.cpp
// Scalar deleting destructor of FeslUnknown_00439280 (vftable 0x00AE5674, base
// 0x00AE1A0C).
// FUNCTION: 0x00439280 Fesl::FeslUnknown_00439280::`scalar deleting destructor'
namespace Fesl
{
FeslUnknown_00439280::FeslUnknown_00439280(int)
{
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x0043A470_FUN_0043A470.cpp
// Selects an entry when the index is within the retrieved range.
// FUNCTION: 0x0043A470
void __fastcall FUN_0043A470(Object *self, void *, int index)
{
    Service *service = DAT_00C1D9E4->f3c();
    Result *result = service->FUN_00439C00(self->unk04);
    if (index >= 0 && index < result->last - result->first)
        self->unk78 = index;
}
