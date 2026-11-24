#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"

// FUNCTION: 0x00A2AEB0
Gff4::FlatRef* Gff4::FlatFile::GetRefAtOffset(FlatRef* out, unsigned int offset)
{
    // the block's template index is the low word of the type word recorded when it was appended
    out->Set(this, *(unsigned short*)refs.Find(offset), offset);
    return out;
}
