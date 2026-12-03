// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
#include "DirtySDK/TagField.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_00421FB0.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/SystemService.h"
#include "Fesl/GameSummaryService.h"
#include "TransactorImpl.h"
#include <stdio.h>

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
    Reset();
}

#include <stddef.h>
#include <stdlib.h>
#include <new>

// From src/ThirdParty_Fesl/0x004261B0_FUN_004261B0.cpp
// Reads the next achievement record and advances the iterator.
// FUNCTION: 0x004261B0
bool Fesl::NextChunkReader::ReadNextDefinition(AchievementDefinitionRecord *out)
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
    char *key = reinterpret_cast<char *>(&keybuf);
    char *value = reinterpret_cast<char *>(&valuebuf);
    char *date = reinterpret_cast<char *>(&datebuf);
    sprintf(key, "achievements.%d.ownerId", index);
    union {
        __int64 id;
        struct
        {
            unsigned low, high;
        };
    } u;
    u.id = -1;
    unsigned char *p = owner->Find(key);
    if (p)
    {
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(value), 64,
                                    reinterpret_cast<unsigned char *>(const_cast<char *>("")));
        sscanf(value, "%I64d", &u.id);
    }
    if ((u.high & u.low) == 0xffffffff)
        return false;
    reinterpret_cast<unsigned *>(&out->owner.id)[1] = u.high;
    reinterpret_cast<unsigned *>(&out->owner.id)[0] = u.low;
    out->owner.type = 1;
    sprintf(key, "achievements.%d.count", index);
    p = owner->Find(key);
    out->count = p ? DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(p), 0) : 0;
    sprintf(key, "achievements.%d.name", index);
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(out->name), 32,
                                    reinterpret_cast<unsigned char *>(const_cast<char *>("")));
    else
        out->name[0] = 0;
    sprintf(key, "achievements.%d.groupName", index);
    char *group = out->group;
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(group), 32,
                                    reinterpret_cast<unsigned char *>(const_cast<char *>("")));
    else
        group[0] = 0;
    date[0] = 0;
    sprintf(key, "achievements.%d.date", index);
    p = owner->Find(key);
    if (p)
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(date), 32,
                                    reinterpret_cast<unsigned char *>(const_cast<char *>("")));
    else
        date[0] = 0;
    out->date.Parse(date);
    ++index;
    return true;
}

// From src/ThirdParty_Fesl/0x00427090_FUN_00427090.cpp
// Constructs and dispatches a temporary message.
// FUNCTION: 0x00427090
void Fesl::SystemService::HandlePing(void *)
{
    unsigned char buffer[32];
    TxnPacket fields(buffer, 32);
    Ping(&fields);
    reinterpret_cast<TransactorImpl *>(vf00())->SendResponse(&fields);
}

// From src/ThirdParty_Fesl/0x00427130_FUN_00427130.cpp
// Maps the goodbye reason to an error and reports it.
// FUNCTION: 0x00427130
void Fesl::SystemService::HandleGoodbye(void *value)
{
    TxnPacket *owner = static_cast<TxnPacket *>(value);
    int buffer[64];
    unsigned char *field = owner->Find("reason");
    int reason = field ? DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(field), 0) : 0;
    int error = 0;
    if (reason == 4)
        error = -207;
    else if (reason == 2)
        error = -204;
    sprintf(reinterpret_cast<char *>(buffer), "Goodbye received - code %i, err %i", reason, error);
    DAT_00C1DA20->ReportError(error, 4, 5, reinterpret_cast<char *>(buffer));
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
