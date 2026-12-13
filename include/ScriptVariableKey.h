#pragma once
#include "ECBase/ECString.h"
class ScriptVariableNames;
class ScriptVariableKey
{
  public:
    ScriptVariableNames *table;
    unsigned mode;
    bool NameEquals_wstring(const ECBase::ECString &other) const; // 0x004E77E0
    __forceinline ScriptVariableKey() : table(0)
    {
    }
    void Init(ScriptVariableNames *table, const wchar_t *name, int mode);
    ScriptVariableKey(ScriptVariableNames *table, ECBase::ECString *name_wstring, int mode); // 0x004E8960
    ECBase::ECString GetName();                                                              // 0x00702930
    ECBase::ECString GetName() const;                                                        // 0x00702760
    bool operator==(const ScriptVariableKey &other) const;                                   // 0x00702970
};
