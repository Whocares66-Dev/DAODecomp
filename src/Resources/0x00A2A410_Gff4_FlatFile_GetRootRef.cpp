#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"

// FUNCTION: 0x00A2A410
Gff4::FlatRef* Gff4::FlatFile::GetRootRef(FlatRef* out)
{
    out->Set(this, 0, 0);
    return out;
}
