// Candidate for 0x00A2A410 Gff4::FlatFile::GetRootRef. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Supplement the header's FlatFile with this nonvirtual member declaration.
// The verified header supplies the complete layout and all other declarations.
#define AddString(arg) AddString(arg); void* GetRootRef(void* out)
#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)
#undef AddString

// FUNCTION: 0x00A2A410
void* Gff4::FlatFile::GetRootRef(void* out)
{
    ((Gff4::FlatRef*)out)->Set(this, 0, 0);
    return out;
}
