#include <stdio.h>
#include <string.h>
#include "TransactorImpl.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00422230.h"
#include "Fesl/FeslUnknown_004229A0.h"
#include "Fesl/FeslUnknown_004230A0.h"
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

// From src/ThirdParty_Fesl/0x00420850_FUN_00420850.cpp
// FUNCTION: 0x00420850
void TransactorImpl::OnClosed()
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    logger->Write("conn broken\n");
    unk33C0->FUN_00423500(0, 0);
}

// From src/ThirdParty_Fesl/0x00420880_FUN_00420880.cpp
// Logs a connection error and forwards it to the connection state listeners.
// FUNCTION: 0x00420880
void TransactorImpl::OnError(int error)
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    int local = error;
    logger->Printf(0, "conn err %d\n", error);
    unk33C0->FUN_00423500(0, reinterpret_cast<int>(&local));
}

static __forceinline bool ReadDefinitionString(Fesl::FeslUnknown_0041F960 *owner, const char *key, char *out)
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

// From src/ThirdParty_Fesl/0x00421FF0_FUN_00421FF0.cpp
// Reads the next achievement definition and advances the index.
// FUNCTION: 0x00421FF0
bool Fesl::FeslUnknown_00422230::FUN_00421FF0(FeslUnknown_00426370 *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiDefs.%d.name", index);
    if (!ReadDefinitionString(owner, key, out->key))
        return false;
    sprintf(key, "achiDefs.%d.groupName", index);
    ReadDefinitionString(owner, key, out->group);
    unsigned char *value;
    sprintf(key, "achiDefs.%d.pos", index);
    value = owner->FUN_0041FC40(key);
    out->id = value ? FieldNumber(value, -1) : -1;
    sprintf(key, "achiDefs.%d.attribs.{", index);
    out->fields.FUN_0041D200(owner, key, "}");
    ++index;
    return true;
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

// From src/ThirdParty_Fesl/0x004229A0_FUN_004229A0.cpp
// Reads memcheck entries and combines the stored text with the salt.
// FUNCTION: 0x004229A0
Fesl::FeslUnknown_004229A0::FeslUnknown_004229A0(FeslUnknown_0041F960 *owner)
{
    this->owner = owner;
    this->text[0] = 0;
    unsigned char *p = owner->FUN_0041FC40("salt");

    this->salt = p ? FieldNumber(p, 0) : 0;
    p = this->owner->FUN_0041FC40("type");
    int type = p ? FieldNumber(p, 0) : 0;
    int i = 0;
    p = this->owner->FUN_0041FC40("memcheck.[]");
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
                p = this->owner->FUN_0041FC40((char *)&addrkey);
                if (ReadMemcheckString(p, value))
                    sscanf((char *)&value, "0x%x", &entries[i].addr);
                else
                    entries[i].addr = 0;
                p = this->owner->FUN_0041FC40((char *)&lenkey);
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

// From src/ThirdParty_Fesl/0x004230A0_FUN_004230A0.cpp
// Initializes game and session identifiers and state from tag fields.
// FUNCTION: 0x004230A0
Fesl::FeslUnknown_004230A0 *Fesl::FeslUnknown_004230A0::FUN_004230A0(FeslUnknown_0041F960 *p)
{
    int storage[16];
    char *buf = (char *)storage;
    owner = p;
    *(volatile char *)gameId = 0;
    *(volatile char *)sessionId = 0;
    unsigned char *v = static_cast<FeslUnknown_0041F960 *volatile &>(owner)->FUN_0041FC40("gameId");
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
