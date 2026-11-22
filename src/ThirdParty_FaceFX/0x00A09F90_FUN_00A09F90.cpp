#include <new>
#include "OC3Ent/Face/FxString.h"  // verified class header (tools/adopt.py)
extern const char DAT_00B5728C[];

// FUNCTION: 0x00A09F90
OC3Ent::Face::FxString* FUN_00A09F90(OC3Ent::Face::FxString* p)
{
    volatile int zero;
    __assume(p != 0);
    zero = 0;
    p->OC3Ent::Face::FxString::FxString(DAT_00B5728C, -1);
    return p;
}
