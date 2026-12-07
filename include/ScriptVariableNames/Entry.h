#pragma once
#include "../ScriptVariableNames.h"

// The pool uses 0x2c-byte entries: the 0x1c-byte string starts at +0x0c.
struct ScriptVariableNames::Entry
{
    ScriptVariableNames *ownerTable;
    int id;
    unsigned nameCRC;
    ECBase::ECString name;
    Entry *next;
    bool NameEquals_wcharptr(unsigned short *text) const;
    bool NameEquals_wstring(const ECBase::ECString *other);
    const ECBase::ECString &GetName() const;
};

typedef char ScriptVariableNameEntry_size[sizeof(ScriptVariableNames::Entry) == 0x2c ? 1 : -1];
