#pragma once
#include "ScriptVariableNames/String.h"
#include "ScriptVariableNames/Entry.h"
class ScriptVariableKey {
public:
    ScriptVariableNames* table;
    unsigned mode;
    bool NameEquals_wstring(ECBase::ECString* other);
    ScriptVariableKey(void* table, wchar_t* name, int mode);
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
    std::wstring* GetName(std::wstring* outWString);
    void* GetName(std::wstring* outWString) const;
    ECBase::ECString GetName();
    bool operator==(ScriptVariableKey* other);
};
