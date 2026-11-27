#include "Fesl/FeslUnknown_00421B90.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>
#include <string.h>

extern unsigned char DAT_00ADFF52[];

namespace Fesl {
__forceinline bool ReadString(FeslUnknown_0041F960 *owner, const char *key,
                              char *out, int length) {
  unsigned char *value = owner->FUN_0041FC40(key);
  if (value) {
    DirtySDK::TagFieldGetString(value, reinterpret_cast<unsigned char *>(out),
                                length, DAT_00ADFF52);
    return true;
  }
  out[0] = 0;
  return false;
}
__forceinline int ReadNumber(FeslUnknown_0041F960 *owner, const char *key,
                             int def) {
  unsigned char *value = owner->FUN_0041FC40(key);
  return value ? DirtySDK::TagFieldGetNumber(
                     reinterpret_cast<const char *>(value), def)
               : def;
}

// FUNCTION: 0x00421B90
bool FeslUnknown_00421B90::FUN_00421B90(FeslUnknown_0041F960 *owner,
                                        int index) {
  struct {
    int data[16];
  } buffer;
  char *key = (char *)&buffer;
  key[0] = 0;
  memset(key + 1, 0, 63);
  sprintf(key, "countryList.%d.description", index);
  if (!ReadString(owner, key, description, 128))
    return false;
  sprintf(key, "countryList.%d.ISOCode", index);
  ReadString(owner, key, iso, 4);
  sprintf(key, "countryList.%d.parentalControlAgeLimit", index);
  age = ReadNumber(owner, key, 18);
  sprintf(key, "countryList.%d.registrationAgeLimit", index);
  registrationAge = ReadNumber(owner, key, 13);
  sprintf(key, "countryList.%d.allowEmailsDefaultValue", index);
  emails = ReadNumber(owner, key, 0) != 0;
  return true;
}

} // namespace Fesl
