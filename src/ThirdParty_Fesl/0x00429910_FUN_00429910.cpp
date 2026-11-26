#include <Fesl/TitleParameters.h>

// Returns the embedded ClubManagerParameters subobject at +0x204 (vftable 0x00AE40E8 slots 10 and 11).
// FUNCTION: 0x00429910
void* Fesl::TitleParameters::GetClubManagerParameters() {
    return clubManagerParameters;
}
