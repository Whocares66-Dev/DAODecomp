// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "DirtySDK/TagField.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/ChangeRecord.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>

static __forceinline bool ReadTagString(Fesl::TxnPacket *owner, const char *key, char *out, int size)
{
    unsigned char *f = owner->Find(key);
    if (f)
    {
        DirtySDK::TagFieldGetString(f, reinterpret_cast<unsigned char *>(out), size,
                                    reinterpret_cast<unsigned char *>(const_cast<char *>("")));
        return true;
    }
    *out = 0;
    return false;
}

static __forceinline int ReadTagNumber(Fesl::TxnPacket *owner, const char *key)
{
    unsigned char *f = owner->Find(key);
    if (f)
        return DirtySDK::TagFieldGetNumber(reinterpret_cast<const char *>(f), 0);
    return 0;
}

static __forceinline void DispatchStatus(Fesl::MemberCallback *cb, Fesl::TxnPacket *value, void *data, int extra)
{
    typedef void(__cdecl * DispatchFn)(Fesl::MemberCallback *, Fesl::TxnPacket *, void *, int);
    typedef void(__cdecl * PlainFn)(Fesl::TxnPacket *, void *, int);
    if (cb->dispatch)
        reinterpret_cast<DispatchFn>(cb->dispatch)(cb, value, data, extra);
    else if (cb->storage.plain)
        reinterpret_cast<PlainFn>(cb->storage.plain)(value, data, extra);
}

// From src/ThirdParty_Fesl/0x004222B0_FUN_004222B0.cpp
// Reads the next change's name, type and date from tag fields.
// FUNCTION: 0x004222B0
bool Fesl::AchievementRecordReader::ReadNextChange(ChangeRecord *out)
{
    struct Buffer32
    {
        int data[8];
    };
    struct Buffer64
    {
        int data[16];
    };
    Buffer32 d;
    Buffer64 k;
    char *date = reinterpret_cast<char *>(&d);
    char *key = reinterpret_cast<char *>(&k);
    sprintf(key, "changes.%d.name", index);
    if (!ReadTagString(owner, key, out->name, 32))
        return false;
    sprintf(key, "changes.%d.typeId", index);
    out->type = ReadTagNumber(owner, key);
    date[0] = 0;
    sprintf(key, "changes.%d.date", index);
    ReadTagString(owner, key, date, 32);
    out->date.Parse(date);
    ++index;
    return true;
}

// From src/ThirdParty_Fesl/0x00422670_FUN_00422670.cpp
// Invokes the registered callback, or its fallback, with the object's data.
// FUNCTION: 0x00422670
void Fesl::PendingTransaction::InvokeStatusCallback(TxnPacket *value)
{
    DispatchStatus(&statusCallback, value, payload, payloadSize);
}
