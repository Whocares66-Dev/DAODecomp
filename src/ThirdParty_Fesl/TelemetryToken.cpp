// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TelemetryToken.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <string.h>

namespace Fesl
{
// FUNCTION: 0x00421D40
TelemetryToken *TelemetryToken::FUN_00421D40(TxnPacket *fields)
{
    memset(token, 0, sizeof(token));
    fields->FUN_004202F0("telemetryToken", token, sizeof(token));
    unsigned char *output = enabled;
    memset(output, 0, sizeof(enabled));
    unsigned char *value = fields->FUN_0041FC40("enabled");
    if (value)
        DirtySDK::TagFieldGetString(value, output, sizeof(enabled), (unsigned char *)"");
    else
        *output = 0;
    output = disabled;
    memset(output, 0, sizeof(disabled));
    value = fields->FUN_0041FC40("disabled");
    if (value)
        DirtySDK::TagFieldGetString(value, output, sizeof(disabled), (unsigned char *)"");
    else
        *output = 0;
    return this;
}
} // namespace Fesl
