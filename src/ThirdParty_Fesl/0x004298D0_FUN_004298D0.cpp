#include <Fesl/TitleParameters.h>

// Returns the embedded ServerInfo subobject at +0x88 (vftable 0x00AE40E8 slots 2 and 3).
// FUNCTION: 0x004298D0
void* Fesl::TitleParameters::GetServerInfo() {
    return serverInfo;
}
