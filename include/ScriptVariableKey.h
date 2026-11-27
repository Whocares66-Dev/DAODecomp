#pragma once
#include "ECBase/ECString.h"
class ScriptVariableNames;
class ScriptVariableKey {
public:
  ScriptVariableNames *table;
  unsigned mode;
  bool NameEquals_wstring(ECBase::ECString *other);
  __forceinline ScriptVariableKey() : table(0) {}
  ScriptVariableKey(void *table, wchar_t *name, int mode);
  void *ScriptVariableKey_wstring(void *table, ECBase::ECString *name_wstring,
                                  int mode);
  ECBase::ECString *GetName(ECBase::ECString *outWString);
  void *GetName(ECBase::ECString *outWString) const;
  ECBase::ECString GetName();
  bool operator==(ScriptVariableKey *other);
};
