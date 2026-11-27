#include "Fesl/FeslUnknown_00421D40.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"
#include <string.h>

namespace Fesl {

// FUNCTION: 0x00421D40
FeslUnknown_00421D40 *
FeslUnknown_00421D40::FUN_00421D40(FeslUnknown_0041F960 *fields) {
  memset(token, 0, sizeof(token));
  fields->FUN_004202F0("telemetryToken", token, sizeof(token));
  unsigned char *output = enabled;
  memset(output, 0, sizeof(enabled));
  unsigned char *value = fields->FUN_0041FC40("enabled");
  if (value)
    DirtySDK::TagFieldGetString(value, output, sizeof(enabled),
                                reinterpret_cast<unsigned char *>(""));
  else
    *output = 0;
  output = disabled;
  memset(output, 0, sizeof(disabled));
  value = fields->FUN_0041FC40("disabled");
  if (value)
    DirtySDK::TagFieldGetString(value, output, sizeof(disabled),
                                reinterpret_cast<unsigned char *>(""));
  else
    *output = 0;
  return this;
}

} // namespace Fesl
