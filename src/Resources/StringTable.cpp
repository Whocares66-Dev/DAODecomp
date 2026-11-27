#include "StringTable.h"
#include "ECBase/ECString.h"

// From src/Resources/0x00474240_StringTable_GetStringAtOffset.cpp
// FUNCTION: 0x00474240
void *__cdecl StringTable::GetStringAtOffset(void *out, void *blob,
                                             int offset) {
  volatile int z = 0;
  const wchar_t *s;
  if (offset != -1)
    s = (const wchar_t *)(*(int *)((char *)blob + 8) + 4 + offset);
  else
    s = L"";
  ((ECBase::ECString *)out)->ECBase::ECString::ECString(s);
  return out;
}
