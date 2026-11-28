// Candidate for 0x00A56370 Core::PointerArray::Free. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

#include "Core/PointerArray.h"

class Owner
{
  public:
    int unk0;
    Core::PointerArray arr; // at +4
    void Forward();
};

// FUNCTION: 0x00A56370
void Owner::Forward()
{
    arr.Free();
}
