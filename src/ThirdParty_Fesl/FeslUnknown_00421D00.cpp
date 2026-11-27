#include "Fesl/FeslUnknown_00421D00.h"
#include "Fesl/FeslUnknown_0041CC90.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>

namespace Fesl {

// FUNCTION: 0x00421D00
FeslUnknown_00421D00 *
FeslUnknown_00421D00::FUN_00421D00(FeslUnknown_0041F960 *fields) {
  count = 0;
  owner = fields;
  const char *value =
      reinterpret_cast<const char *>(fields->FUN_0041FC40("userInfo.[]"));
  count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
  return this;
}

// FUNCTION: 0x00425C60
bool FeslUnknown_00421D00::FUN_00425C60(unsigned index,
                                        FeslUnknown_0041CC90 *out) {
  int buffer[16];
  char *key = reinterpret_cast<char *>(buffer);
  if (!out || index >= count)
    return false;
  sprintf(key, "userInfo.%i.userName", index);
  FeslUnknown_0041F960 *fields = owner;
  unsigned char *value = fields->FUN_0041FC40(key);
  if (value)
    DirtySDK::TagFieldGetString(value,
                                reinterpret_cast<unsigned char *>(out->name),
                                64, reinterpret_cast<unsigned char *>(""));
  else
    out->name[0] = 0;
  sprintf(key, "userInfo.%i.userId", index);
  out->userId = owner->FUN_00424630(key, 0);
  sprintf(key, "userInfo.%i.masterUserId", index);
  fields = owner;
  out->masterUserId = fields->FUN_00424630(key, 0);
  sprintf(key, "userInfo.%i.xuid", index);
  out->xuid = owner->FUN_00424630(key, 0);
  sprintf(key, "userInfo.%i.namespace", index);
  fields = owner;
  char *nameSpace = out->nameSpace;
  value = fields->FUN_0041FC40(key);
  if (value)
    DirtySDK::TagFieldGetString(value,
                                reinterpret_cast<unsigned char *>(nameSpace),
                                16, reinterpret_cast<unsigned char *>(""));
  else
    nameSpace[0] = 0;
  return true;
}

} // namespace Fesl
