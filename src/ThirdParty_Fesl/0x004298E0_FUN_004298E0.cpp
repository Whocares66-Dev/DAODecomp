#include <Fesl/TitleParameters.h>

// Returns the embedded FrameworkParameters subobject at +0x1A4 (vftable 0x00AE40E8 slots 4 and 5).
// FUNCTION: 0x004298E0
void* Fesl::TitleParameters::GetFrameworkParameters() {
    return frameworkParameters;
}
