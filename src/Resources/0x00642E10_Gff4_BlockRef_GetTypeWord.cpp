#include "Gff4/BlockRef.h"
// Candidate for 0x00642E10 Gff4::BlockRef::GetTypeWord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {


}

// FUNCTION: 0x00642E10
int* Gff4::BlockRef::GetTypeWord(int* out)
{
    *out = offset;
    return out;
}
