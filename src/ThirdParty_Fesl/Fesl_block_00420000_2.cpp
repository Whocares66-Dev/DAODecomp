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
