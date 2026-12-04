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

// From src/ThirdParty_Fesl/0x004229A0_FUN_004229A0.cpp
// Reads memcheck entries and combines the stored text with the salt.
// FUNCTION: 0x004229A0
Fesl::MemCheckRequest::MemCheckRequest(TxnPacket *owner)
{
    this->owner = owner;
    this->text[0] = 0;
    const char *p = owner->Find("salt");

    this->salt = p ? FieldNumber(p, 0) : 0;
    p = this->owner->Find("type");
    int type = p ? FieldNumber(p, 0) : 0;
    int i = 0;
    p = this->owner->Find("memcheck.[]");
    if (!p)
        return;
    {
        int count = FieldNumber(p, 0);
        if (count > 0)
        {
            MemcheckEntry entries[32];
            MemcheckText32 addrkey, lenkey, value;
            for (; i < count; ++i)
            {
                sprintf((char *)&addrkey, "memcheck.%d.addr", i);
                sprintf((char *)&lenkey, "memcheck.%d.len", i);
                p = this->owner->Find((char *)&addrkey);
                if (ReadMemcheckString(p, value))
                    sscanf((char *)&value, "0x%x", &entries[i].addr);
                else
                    entries[i].addr = 0;
                p = this->owner->Find((char *)&lenkey);
                entries[i].len = p ? FieldNumber(p, 0) : 0;
            }
            if (!type)
                this->text[0] = 0;
            unsigned n = 0;
            MemcheckText16 buf = {{0}};
            strncpy((char *)&buf, this->text, 8);
            sscanf((char *)&buf, "%x", &n);
            n ^= this->salt;
            sprintf((char *)&buf, "%08x", n);
            strncpy(this->text, (char *)&buf, 8);
        }
    }
}
