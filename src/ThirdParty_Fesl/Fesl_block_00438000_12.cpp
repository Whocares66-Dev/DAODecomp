// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "Fesl/FeslDateTime.h"
struct FeslTagOwner
{
    bool IsDwordSet_0x20();
    unsigned GetDword_0x20();
};

struct FeslRecord
{
    int data[38];
};

struct FeslChunkFlag
{
    int data[3];
    FeslChunkFlag(FeslTagOwner *owner);
    bool FUN_00426520(FeslRecord *record);
};

struct Dest
{
    int data[28];
    Dest *FUN_004373D0(const FeslRecord *record);
    void *FUN_00437920(const Dest *src);
};

struct Links
{
    Links *next;
    Links *prev;
};

struct Node
{
    Links links;
    Dest value;
};

struct HistoryList
{
    Links head;
    struct
    {
    } allocator;
};

// The destructor at 0x00438FB0 clears this object's list at +0x68.
struct FeslValue
{
    int pad0[26];
    HistoryList history;
    void FUN_00439050(FeslTagOwner *owner, int unused);
};

struct FeslObject
{
    void FUN_00437B60(FeslValue *, int);
};

typedef void (FeslObject::*Callback)(FeslValue *, int);

struct FeslContainer
{
    void FUN_00437E20(Callback callback, FeslValue *object, int status);
};

struct ManagerResult
{
    int pad0[40];
    FeslContainer container;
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
    virtual ManagerResult *f15();
};

extern Manager *DAT_00C1D9E4;

void *__stdcall FUN_0041CE80(unsigned size, int flags);
FeslRecord *__fastcall FUN_004221B0(FeslRecord *record);
int __fastcall FUN_00437650(int *self, int, int status);

// These calls pass the object in ECX and the arguments on the stack.
typedef void *(__thiscall *Allocate)(void *, unsigned, int);
typedef int(__thiscall *MapStatus)(ManagerResult *, int);

#include "Stub.h"
#include "dao_vc8_intrin.h"
namespace Physics
{
class MemoryReadStream
{
  public:
    void vfunction8(const char *) throw();
};
} // namespace Physics

struct FeslBaseObj
{
    virtual ~FeslBaseObj();
    int unk04, unk08, unk0C;
    char pad10[8];
    char unk18;
    char pad19[0x1F];
    int unk38;
    FeslBaseObj()
    {
        _ReadWriteBarrier();
        unk04 = 0;
        unk08 = 0;
        unk0C = 0;
        Physics::MemoryReadStream *s = (Physics::MemoryReadStream *)pad10;
        s->vfunction8("EASTL vector");
        ((Stub *)s)->NoOp_4("EASTL vector_map");
        unk18 = 0;
        unk38 = 0;
    }
};
// Destroys the element range and releases its storage; inlined into the
// deleting destructor 0x0043A4C0.
struct FeslBaseObjRange
{
    void FUN_00438ED0(int first, int last); // 0x00438ED0
};
struct FeslBaseObjAllocator
{
    void FUN_0041CEC0(void *memory, unsigned size); // 0x0041CEC0
};
FeslBaseObj::~FeslBaseObj()
{
    ((FeslBaseObjRange *)&unk04)->FUN_00438ED0(unk04, unk08);
    if (unk04)
        ((FeslBaseObjAllocator *)pad10)->FUN_0041CEC0((void *)unk04, (unsigned)((unk0C - unk04) >> 5 << 5));
}
// A vector_map with two ids, a counter and a timestamp (vftable 0x00AE5708).
class FeslTimedMap : public FeslBaseObj
{
  public:
    char unk3C;
    char pad3D[0x1F];
    int unk5C, unk60, unk64;
    Fesl::FeslDateTime dateTime;
    char unk74;
    virtual ~FeslTimedMap() {} // inlined into its deleting destructor 0x0043A5D0 (vftable slot 0)
    FeslTimedMap();
};

// From src/ThirdParty_Fesl/0x00439050_FUN_00439050.cpp
// Appends the response's history entries and notifies listeners of the mapped
// status.
// FUNCTION: 0x00439050
void FeslValue::FUN_00439050(FeslTagOwner *owner, int unused)
{
    if (!owner->IsDwordSet_0x20())
    {
        FeslChunkFlag flag(owner);
        FeslRecord record;
        FUN_004221B0(&record);
        if (flag.FUN_00426520(&record))
        {
            HistoryList *list = &history;
            void *allocator = &list->allocator;
            do
            {
                Dest entry;
                entry.FUN_004373D0(&record);
                Node *node = static_cast<Node *>(reinterpret_cast<Allocate>(FUN_0041CE80)(allocator, sizeof(Node), 0));
                if (&node->value)
                    node->value.FUN_00437920(&entry);

                node->links.next = &list->head;
                node->links.prev = list->head.prev;
                list->head.prev->next = &node->links;
                list->head.prev = &node->links;
            } while (flag.FUN_00426520(&record));
        }

        ManagerResult *result = DAT_00C1D9E4->f15();
        int status = reinterpret_cast<MapStatus>(FUN_00437650)(result, 0);
        result = DAT_00C1D9E4->f15();
        result->container.FUN_00437E20(&FeslObject::FUN_00437B60, this, status);
    }
    else
    {
        int status = owner->GetDword_0x20();
        ManagerResult *result = DAT_00C1D9E4->f15();
        status = reinterpret_cast<MapStatus>(FUN_00437650)(result, status);
        result = DAT_00C1D9E4->f15();
        result->container.FUN_00437E20(&FeslObject::FUN_00437B60, this, status);
    }
}

// From src/ThirdParty_Fesl/0x0043A570_FUN_0043A570.cpp
// FUNCTION: 0x0043A570
FeslTimedMap::FeslTimedMap()
{
    unk5C = -1;
    unk60 = -1;
    unk3C = 0;
    unk64 = 0;
    unk74 = 0;
}
