#include "OC3Ent/Face/FxLinkFn.h"
#include "OC3Ent/Face/FxClampedLinearLinkFn.h"
#include "OC3Ent/Face/FxName.h"
void __fastcall FUN_00A0CCF0(OC3Ent::Face::FxName**);
namespace OC3Ent { namespace Face {
void FxFree(void*, int);
struct FxArrayNames { FxName* p; int capacity; int count; ~FxArrayNames() { FUN_00A0CCF0(&p); } };
// Destroys the name and allocation arrays and then the link function base.
// FUNCTION: 0x00A11560
FxClampedLinearLinkFn::~FxClampedLinearLinkFn() {}
} }
