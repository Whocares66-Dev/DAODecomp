#include <Fesl/TitleParameters.h>

// Returns the embedded GameManagerParameters subobject at +0x21C (vftable 0x00AE40E8 slots 12 and 13).
// FUNCTION: 0x00429920
void* Fesl::TitleParameters::GetGameManagerParameters() {
    return gameManagerParameters;
}
