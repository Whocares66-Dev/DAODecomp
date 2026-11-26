#include <Fesl/TitleParameters.h>

// Returns the embedded AssociationManagerParameters subobject at +0x1F8 (vftable 0x00AE40E8 slots 8 and 9).
// FUNCTION: 0x00429900
void* Fesl::TitleParameters::GetAssociationManagerParameters() {
    return associationManagerParameters;
}
