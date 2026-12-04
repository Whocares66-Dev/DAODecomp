// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include <stdio.h>
#include <string.h>
#include "TransactorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/MemCheckRequest.h"
#include "Fesl/GameRecord.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/FeslUnknown_00426370.h"
#include "DirtySDK/TagField.h"

static __forceinline int FieldNumber(const char *field, int fallback)
{
    return DirtySDK::TagFieldGetNumber(field, fallback);
}

static __forceinline void FieldString(const char *field, char *out, int size)
{
    DirtySDK::TagFieldGetString(field, out, size, "");
}

static __forceinline bool ReadDefinitionString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    const char *field = owner->Find(key);
    if (field)
    {
        FieldString(field, out, 32);
        return true;
    }
    out[0] = 0;
    return false;
}

struct MemcheckText32
{
    int v[8];
};

__forceinline bool ReadMemcheckString(const char *p, MemcheckText32 &value)
{
    if (p)
    {
        FieldString(p, (char *)&value, 32);
        return true;
    }
    ((char *)&value)[0] = 0;
    return false;
}

// From src/ThirdParty_Fesl/0x004230A0_FUN_004230A0.cpp
// Initializes game and session identifiers and state from tag fields.
// FUNCTION: 0x004230A0
Fesl::GameRecord *Fesl::GameRecord::Read(TxnPacket *p)
{
    int storage[16];
    char *buf = (char *)storage;
    owner = p;
    *(volatile char *)gameId = 0;
    *(volatile char *)sessionId = 0;
    const char *v = static_cast<TxnPacket *volatile &>(owner)->Find("gameId");
    if (v)
        FieldString(v, buf, 64);
    else
        strcpy(buf, "<InvalidGameId>");
    strncpy(gameId, buf, 64);
    v = owner->Find("state");
    state = v ? FieldNumber(v, -2) : -2;
    v = owner->Find("sessionId");
    if (v)
    {
        FieldString(v, buf, 64);
        strncpy(sessionId, buf, 64);
    }

    return this;
}
