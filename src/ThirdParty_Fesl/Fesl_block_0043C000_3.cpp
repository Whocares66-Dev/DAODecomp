// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/ListenerList.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00437050.h"
#include <intrin.h>
#include "Stub.h"
#include "Fesl/AllocatorImpl.h"

namespace Physics
{
struct Fesl43C3MemoryReadStream
{
    int pad[2];
    void vfunction8(const char *);
};
} // namespace Physics

struct ExceptionIterator
{
    Fesl::TxnPacket *owner;
    int index;
    bool FUN_004223B0(char *, int, int *);
};
bool __fastcall FUN_004223B0(ExceptionIterator *, void *, char *, int, int *);
struct Fesl43C3Achievement
{
    int name[8];
    int low, high, valid, unk2c, count;
    int date[3];
    Fesl43C3Achievement();
};
struct FeslIterator
{
    Fesl::TxnPacket *owner;
    int index;
    FeslIterator(Fesl::TxnPacket *);
    bool FUN_004263A0(Fesl43C3Achievement *);
};
namespace Fesl
{
} // namespace Fesl
struct Node;
struct Tree
{
    char pad[12];
    Node *head;
    char pad10[0x4cc];
    Tree *FUN_00439420() throw();
    unsigned *FUN_0043BF50(unsigned *);
    void FUN_00438600(Node *) throw();
};
struct Fesl43C3Result
{
    char pad[0x44];
    int count;
};
struct Handler
{
    virtual void Destroy(int);
    virtual void unused();
    virtual Fesl43C3Result *Get(const char *);
};
struct Service
{
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual Fesl::AchievementManagerImpl *Get();
};
int FUN_0041E7B0(int, int, int);

typedef void(__thiscall *Callback)(void *, int, int, int);
struct Fesl43C3ContextB
{
    char pad[0xa0];
    Fesl::ListenerList callbacks;
    void FUN_0043C940(Fesl::TxnPacket *, Handler *);
};
struct LocalTree
{
    virtual void unused();
    Tree tree;
    LocalTree() throw()
    {
        tree.FUN_00439420();
    }
    ~LocalTree() throw()
    {
        tree.FUN_00438600(tree.head);
    }
};
// Reads achievement values and dispatches the resulting status.

extern int(__cdecl *DAT_00BF1E04)(void *, void *);
// Compares two achievement groups through the configured comparator.

#include <new>
struct FeslVecAlloc
{
    void *FUN_0041CE80(unsigned size, int unused);
    void FUN_0041CEC0(void *p, int size);
    int pad;
};
struct FeslStorage
{
    char *first;
    char *last;
    char *end;
    int alloc;
    FeslStorage *FUN_0042A250(char *first, char *last);
};
struct FeslCopyObject
{
    int pad0[15];
    char text[0x20];
    int unk5C, unk60, unk64;
    Fesl::FeslDateTime dateTime;
    unsigned char unk74;
    void FUN_0043C190(const FeslCopyObject &);
    FeslCopyObject &FUN_0043C430(const FeslCopyObject &rhs);
    __forceinline void CopyFrom(const FeslCopyObject &rhs)
    {
        FUN_0043C190(rhs);
        strcpy(text, rhs.text);
        unk5C = rhs.unk5C;
        unk60 = rhs.unk60;
        unk64 = rhs.unk64;
        dateTime = rhs.dateTime;
        unk74 = rhs.unk74;
    }
};
struct FeslRecord
{
    FeslStorage storage;
    FeslCopyObject rest;
    FeslRecord(const FeslRecord &other); // 0x0043CB30
};
struct FeslIter
{
    FeslRecord *p;
    __forceinline FeslIter()
    {
    }
    __forceinline FeslIter(FeslRecord *x) : p(x)
    {
    }
    __forceinline FeslRecord *base() const
    {
        return p;
    }
};
struct FeslFalseType
{
    __forceinline FeslFalseType()
    {
    }
};
FeslIter FUN_0043CB70(FeslIter first, FeslIter last, FeslIter dest, FeslFalseType)
{
    FeslIter cur = dest;
    for (; first.p != last.p; ++first.p, ++cur.p)
        ::new ((void *)cur.p) FeslRecord(*first.p);
    return cur;
}
static __forceinline FeslIter ucopy(FeslIter f, FeslIter l, FeslIter d)
{
    return FUN_0043CB70(f, l, d, FeslFalseType());
}
FeslRecord *FUN_0043CC90(FeslRecord *first, FeslRecord *last, FeslRecord *dest);
struct FeslVector
{
    FeslRecord *mpBegin;
    FeslRecord *mpEnd;
    FeslRecord *mpCapacity;
    FeslVecAlloc mAllocator;
    void FUN_0043B2C0(FeslRecord *first, FeslRecord *last);
    void FUN_0043FEE0(FeslIter position, const FeslRecord &value);
};

// FUNCTION: 0x0043CC90
FeslRecord *FUN_0043CC90(FeslRecord *first, FeslRecord *last, FeslRecord *dest)
{
    while (last != first)
    {
        --last;
        --dest;
        if (last != dest)
            dest->storage.FUN_0042A250(last->storage.first, last->storage.last);
        dest->rest.CopyFrom(last->rest);
    }
    return dest;
}

// From src/ThirdParty_Fesl/0x0043C940_FUN_0043C940.cpp
// FUNCTION: 0x0043C940
void Fesl43C3ContextB::FUN_0043C940(Fesl::TxnPacket *input, Handler *handler)
{
    struct
    {
        int data[318];
    } storage;
    LocalTree *tree = (LocalTree *)&storage;
    tree->LocalTree::LocalTree();
    int status;
    if (!input->HasError())
    {
        ExceptionIterator it;
        it.index = 0;
        struct
        {
            int data[8];
        } namebuf;
        char *name = (char *)&namebuf;
        name[0] = 0;
        int value = 0;
        it.owner = input;
        while (it.FUN_004223B0(name, 32, &value))
        {
            unsigned key = (unsigned)handler->Get(name);
            int saved = value;
            tree->tree.FUN_0043BF50(&key)[0] = saved;
            name[0] = 0;
            value = 0;
        }
        FeslIterator iter(input);
        Fesl43C3Achievement achievement;

        while (iter.FUN_004263A0(&achievement))
            handler->Get((char *)achievement.name)->count = achievement.count;
        FUN_0041E7B0(0x41434849, 0x45564e52, 0);
        unsigned code = input->GetStatus();
        Fesl::AchievementManagerImpl *service = reinterpret_cast<Service *>(DAT_00C1D9E4)->Get();
        status = service->FUN_00437650(code);
        callbacks.FUN_004380E0((Callback)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnClientError),
                               (int)handler, status, (int)tree);
    }
    else
    {
        unsigned code = input->GetStatus();
        if (code == 0x4a4d)
        {
            Fesl::AchievementManagerImpl *service = reinterpret_cast<Service *>(DAT_00C1D9E4)->Get();
            status = service->FUN_00437650(-711);
        }
        else
        {
            code = input->GetStatus();
            Fesl::AchievementManagerImpl *service = reinterpret_cast<Service *>(DAT_00C1D9E4)->Get();
            status = service->FUN_00437650(code);
        }
        callbacks.FUN_004380E0((Callback)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnClientError),
                               (int)handler, status, (int)tree);
    }
    handler->Destroy(0);
    Fesl::Allocator::GetInstance()->vf08_Free(handler, 2);
    tree->LocalTree::~LocalTree();
}

// From src/ThirdParty_Fesl/0x0043CD40_FUN_0043CD40.cpp
// FUNCTION: 0x0043CD40
bool FUN_0043CD40(Fesl::FeslUnknown_00437050 a, Fesl::FeslUnknown_00437050 b) throw()
{
    return DAT_00BF1E04(&a, &b) < 0;
}

// FUNCTION: 0x0043CE30 Fesl::FeslUnknown_00437050::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x0043FEE0_FUN_0043FEE0.cpp
// Inserts a record at the requested position, growing the buffer when full.
// FUNCTION: 0x0043FEE0
void FeslVector::FUN_0043FEE0(FeslIter position, const FeslRecord &value)
{
    if (mpEnd != mpCapacity)
    {
        const FeslRecord *pValue = &value;
        FeslRecord *pPosition = position.base();
        if (pValue >= pPosition && pValue < mpEnd)
            ++pValue;
        ::new ((void *)mpEnd) FeslRecord(*(mpEnd - 1));
        FUN_0043CC90(pPosition, mpEnd - 1, mpEnd);
        if (pValue != pPosition)
            pPosition->storage.FUN_0042A250(pValue->storage.first, pValue->storage.last);
        pPosition->rest.FUN_0043C430(pValue->rest);
        ++mpEnd;
    }
    else
    {
        unsigned nPrevSize = unsigned(mpEnd - mpBegin);
        unsigned nNewSize = nPrevSize ? (2 * nPrevSize) : 1;
        FeslRecord *pNewData = nNewSize ? (FeslRecord *)mAllocator.FUN_0041CE80(nNewSize * sizeof(FeslRecord), 0) : 0;
        FeslRecord *pNewEnd = ucopy(FeslIter(mpBegin), position, FeslIter(pNewData)).base();
        ::new ((void *)pNewEnd) FeslRecord(value);
        pNewEnd = ucopy(position, FeslIter(mpEnd), FeslIter(++pNewEnd)).base();
        FUN_0043B2C0(mpBegin, mpEnd);
        if (mpBegin)
            mAllocator.FUN_0041CEC0(mpBegin, (mpCapacity - mpBegin) * sizeof(FeslRecord));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}
