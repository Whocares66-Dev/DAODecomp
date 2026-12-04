// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/TelemetryToken.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <string.h>

namespace Fesl
{
// FUNCTION: 0x00421D40
TelemetryToken::TelemetryToken(TxnPacket *fields)
{
    memset(token, 0, sizeof(token));
    fields->GetBinaryField("telemetryToken", token, sizeof(token));
    unsigned char *output = enabled;
    memset(output, 0, sizeof(enabled));
    const char *value = fields->Find("enabled");
    if (value)
        DirtySDK::TagFieldGetString(value, reinterpret_cast<char *>(output), sizeof(enabled), "");
    else
        *output = 0;
    output = disabled;
    memset(output, 0, sizeof(disabled));
    value = fields->Find("disabled");
    if (value)
        DirtySDK::TagFieldGetString(value, reinterpret_cast<char *>(output), sizeof(disabled), "");
    else
        *output = 0;
}
} // namespace Fesl
