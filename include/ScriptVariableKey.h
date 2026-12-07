#pragma once
#include "ECBase/ECString.h"
class ScriptVariableNames;
class ScriptVariableKey
{
  public:
    ScriptVariableNames *table;
    unsigned mode;
    bool NameEquals_wstring(ECBase::ECString *other);
    __forceinline ScriptVariableKey() : table(0)
    {
    }
    void Init(ScriptVariableNames *table, wchar_t *name, int mode);
    void *ScriptVariableKey_wstring(ScriptVariableNames *table, ECBase::ECString *name_wstring, int mode);
    ECBase::ECString GetName();
    ECBase::ECString GetName() const;
    bool operator==(ScriptVariableKey *other);
};
