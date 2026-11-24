#include "Gff4/BlockRef.h"
namespace Gff4 {


}

// FUNCTION: 0x004DD910
void* Gff4::BlockRef::AppendStructListElement(void* outRef)
{
    unsigned int n = GetListCount();
    n = n + 1;
    ResizeList(n);
    GetStructListElement(outRef, n);
    return outRef;
}
