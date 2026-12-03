// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
#include "DirtySDK/TagField.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/SystemService.h"
#include "Fesl/GameSummaryService.h"
#include "TransactorImpl.h"
#include <stdio.h>
class TagFieldOwner
{
  public:
    int Find(const char *);
};
class FeslDate
{
  public:
    virtual void f0();
    virtual void Set(const char *);
};
struct FeslAchievement
{
    char name[32];
    unsigned low, high;
    int valid;
    int unk2C;
    int count;
    FeslDate date;
    char pad38[8];
    char group[32];
};
class FeslIterator
{
  public:
    TagFieldOwner *owner;
    int index;
    bool ReadNextDefinition(FeslAchievement *);
};

extern int DAT_00AE19D0;
__forceinline Fesl::TxnPacket::TxnPacket(unsigned char *buffer, int size)
{
    data = reinterpret_cast<char *>(buffer);
    capacity = size;
    length = 0;
    transactionId = 0;
    status = 0;
    flags = 0;
    messageType = 0;
    if (buffer)
        *buffer = 0;
    packetMode = 4;
    encrypted = false;
    last = 0;
    first = 0;
    chunkCount = 1;
    ownsChunks = false;
}

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    FUN_0041F960();
}

#include <stddef.h>
#include <stdlib.h>
#include <new>

// From src/ThirdParty_Fesl/0x004261B0_FUN_004261B0.cpp
// Reads the next achievement record and advances the iterator.
// FUNCTION: 0x004261B0
bool FeslIterator::ReadNextDefinition(FeslAchievement *out)
{
    struct Buffer64
    {
        int data[16];
    };
    struct Buffer32
    {
        int data[8];
    };
    Buffer64 keybuf, valuebuf;
    Buffer32 datebuf;
    char *key = (char *)&keybuf;
    char *value = (char *)&valuebuf;
    char *date = (char *)&datebuf;
    sprintf(key, "achievements.%d.ownerId", index);
    union {
        __int64 id;
        struct
        {
            unsigned low, high;
        };
    } u;
    u.id = -1;
    int p = owner->Find(key);
    if (p)
    {
        DirtySDK::TagFieldGetString((unsigned char *)p, (unsigned char *)value, 64, (unsigned char *)"");
        sscanf(value, "%I64d", &u.id);
    }
    if ((u.high & u.low) == 0xffffffff)
        return false;
    out->high = u.high;
    out->low = u.low;
    out->valid = 1;
    sprintf(key, "achievements.%d.count", index);
    p = owner->Find(key);
    out->count = p ? DirtySDK::TagFieldGetNumber((const char *)p, 0) : 0;
    sprintf(key, "achievements.%d.name", index);
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString((unsigned char *)p, (unsigned char *)out->name, 32, (unsigned char *)"");
    else
        out->name[0] = 0;
    sprintf(key, "achievements.%d.groupName", index);
    char *group = out->group;
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString((unsigned char *)p, (unsigned char *)group, 32, (unsigned char *)"");
    else
        group[0] = 0;
    date[0] = 0;
    sprintf(key, "achievements.%d.date", index);
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString((unsigned char *)p, (unsigned char *)date, 32, (unsigned char *)"");
    else
        date[0] = 0;
    out->date.Set(date);
    ++index;
    return true;
}

// From src/ThirdParty_Fesl/0x00427090_FUN_00427090.cpp
// Constructs and dispatches a temporary message.
// FUNCTION: 0x00427090
void Fesl::SystemService::FUN_00427090(void *)
{
    unsigned char buffer[32];
    TxnPacket fields(buffer, 32);
    Ping(&fields);
    reinterpret_cast<TransactorImpl *>(vf00())->FUN_00430A30(&fields);
}

// From src/ThirdParty_Fesl/0x00427130_FUN_00427130.cpp
// Maps the goodbye reason to an error and reports it.
// FUNCTION: 0x00427130
void __stdcall FUN_00427130(TagFieldOwner *owner)
{
    int buffer[64];
    int field = owner->Find("reason");
    int reason = field ? DirtySDK::TagFieldGetNumber((const char *)field, 0) : 0;
    int error = 0;
    if (reason == 4)
        error = -207;
    else if (reason == 2)
        error = -204;
    sprintf((char *)buffer, "Goodbye received - code %i, err %i", reason, error);
    DAT_00C1DA20->ReportError(error, 4, 5, (char *)buffer);
}

// From src/ThirdParty_Fesl/0x00427DB0_FUN_00427DB0.cpp
// Creates a 12-byte object through the FESL allocator.
// FUNCTION: 0x00427DB0
Fesl::GameSummaryService *FUN_00427DB0(ServiceHubImpl *param)
{
    void *mem;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        mem = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::GameSummaryService), 0);
    else
        mem = malloc(sizeof(Fesl::GameSummaryService));
    if (mem)
        return new (mem) Fesl::GameSummaryService(param);
    return 0;
}
