// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <string.h>
#include "TransactorImpl.h"
#include "Fesl/Debug.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/MemCheckRequest.h"
#include "Fesl/GameRecord.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/FeslUnknown_00426370.h"
#include "DirtySDK/TagField.h"

extern Fesl::Debug *DAT_00C1D9E8;

static __forceinline int FieldNumber(unsigned char *field, int fallback)
{
    return DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(field), fallback);
}

static __forceinline void FieldString(unsigned char *field, char *out, int size)
{
    DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(out), size, (unsigned char *)"");
}

static __forceinline bool ReadDefinitionString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    unsigned char *field = owner->FUN_0041FC40(key);
    if (field)
    {
        FieldString(field, out, 32);
        return true;
    }
    out[0] = 0;
    return false;
}

struct MemcheckText16
{
    int v[4];
};

struct MemcheckText32
{
    int v[8];
};

struct MemcheckEntry
{
    unsigned addr;
    int len;
};

__forceinline bool ReadMemcheckString(unsigned char *p, MemcheckText32 &value)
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
Fesl::GameRecord *Fesl::GameRecord::FUN_004230A0(TxnPacket *p)
{
    int storage[16];
    char *buf = (char *)storage;
    owner = p;
    *(volatile char *)gameId = 0;
    *(volatile char *)sessionId = 0;
    unsigned char *v = static_cast<TxnPacket *volatile &>(owner)->FUN_0041FC40("gameId");
    if (v)
        FieldString(v, buf, 64);
    else
        strcpy(buf, "<InvalidGameId>");
    strncpy(gameId, buf, 64);
    v = owner->FUN_0041FC40("state");
    state = v ? FieldNumber(v, -2) : -2;
    v = owner->FUN_0041FC40("sessionId");
    if (v)
    {
        FieldString(v, buf, 64);
        strncpy(sessionId, buf, 64);
    }

    return this;
}
