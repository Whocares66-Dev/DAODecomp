#include "Fesl/FeslUnknown_00421970.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>

extern unsigned char DAT_00ADFF52[];

namespace Fesl {

static __forceinline bool ReadErrorField(FeslUnknown_0041F960 *owner,
                                         const char *key, char *out, int size) {
  unsigned char *value = owner->FUN_0041FC40(key);
  if (value) {
    DirtySDK::TagFieldGetString(value, reinterpret_cast<unsigned char *>(out),
                                size, DAT_00ADFF52);
    return true;
  }
  *out = 0;
  return false;
}

static __forceinline int ReadErrorCode(FeslUnknown_0041F960 *owner,
                                       const char *key) {
  const char *value = reinterpret_cast<const char *>(owner->FUN_0041FC40(key));
  return value ? DirtySDK::TagFieldGetNumber(value, -1) : -1;
}

// FUNCTION: 0x00421970
bool FeslUnknown_00421970::FUN_00421970(char *name, int *error, int size) {
  int storage[16];
  char *key = reinterpret_cast<char *>(storage);
  sprintf(key, "errorContainer.%d.fieldName", index);
  if (ReadErrorField(owner, key, name, size)) {
    sprintf(key, "errorContainer.%d.fieldError", index);
    *error = ReadErrorCode(owner, key);
    ++index;
    return true;
  }
  index = 0;
  return false;
}

} // namespace Fesl
