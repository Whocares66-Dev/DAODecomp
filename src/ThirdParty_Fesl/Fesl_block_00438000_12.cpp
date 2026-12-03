// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/ListenerList.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/NextChunkReader.h"
#include <EASTL/allocator.h>
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/ContainerAllocator.h"
#include <new>

struct Links
{
    Links *next;
    Links *prev;
};

struct FeslHistoryNode
{
    Links links;
    Fesl::AchievementHistoryEntry value;
};

struct HistoryList
{
    Links head;
    Fesl::ContainerAllocator allocator;
};

// The destructor at 0x00438FB0 clears this object's list at +0x68.
struct FeslValue
{
    int pad0[26];
    HistoryList history;
    void FUN_00439050(Fesl::TxnPacket *owner, int unused);
};

struct FeslObject
{
    void FUN_00437B60(FeslValue *, int);
};

typedef void (FeslObject::*Callback)(FeslValue *, int);

struct ManagerResult
{
    int pad0[40];
    Fesl::ListenerList container;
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

int __fastcall TranslateError(int *self, int, int status);

// These calls pass the object in ECX and the arguments on the stack.
typedef int(__thiscall *MapStatus)(ManagerResult *, int);

#include "dao_vc8_intrin.h"

// From src/ThirdParty_Fesl/0x00439050_FUN_00439050.cpp
// Appends the response's history entries and notifies listeners of the mapped
// status.
// FUNCTION: 0x00439050
void FeslValue::FUN_00439050(Fesl::TxnPacket *owner, int unused)
{
    if (!owner->HasError())
    {
        Fesl::NextChunkReader flag(owner);
        Fesl::AchievementHistoryPacket record;
        if (flag.ReadNextHistory(&record))
        {
            HistoryList *list = &history;
            Fesl::ContainerAllocator *allocator = &list->allocator;
            do
            {
                Fesl::AchievementHistoryEntry entry(&record);
                FeslHistoryNode *node = static_cast<FeslHistoryNode *>(allocator->Allocate(sizeof(FeslHistoryNode), 0));
                if (&node->value)
                    new (&node->value) Fesl::AchievementHistoryEntry(entry);

                node->links.next = &list->head;
                node->links.prev = list->head.prev;
                list->head.prev->next = &node->links;
                list->head.prev = &node->links;
            } while (flag.ReadNextHistory(&record));
        }

        ManagerResult *result = reinterpret_cast<Manager *>(DAT_00C1D9E4)->f15();
        int status = reinterpret_cast<MapStatus>(TranslateError)(result, 0);
        result = reinterpret_cast<Manager *>(DAT_00C1D9E4)->f15();
        result->container.Notify2(
            (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf10), (int)this,
            status);
    }
    else
    {
        int status = owner->GetStatus();
        ManagerResult *result = reinterpret_cast<Manager *>(DAT_00C1D9E4)->f15();
        status = reinterpret_cast<MapStatus>(TranslateError)(result, status);
        result = reinterpret_cast<Manager *>(DAT_00C1D9E4)->f15();
        result->container.Notify2(
            (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf10), (int)this,
            status);
    }
}

// From src/ThirdParty_Fesl/0x0043A570_FUN_0043A570.cpp
// The out-of-line default constructor; the base part (string map, name, display name) is inline.
__forceinline Fesl::AttributedRecord::AttributedRecord()
{
    *name = 0;
    displayName = 0;
}

// FUNCTION: 0x0043A570
Fesl::AchievementDefinitionEntry::AchievementDefinitionEntry()
{
    *key = 0;
    points = -1;
    awardIndex = -1;
    count = 0;
    binary = false;
}
