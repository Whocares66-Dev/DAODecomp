#include "OC3Ent/Face/FxLinkFn.h"
#include "OC3Ent/Face/FxLinearLinkFn.h"
#include "OC3Ent/Face/FxName.h"
void __fastcall FUN_00A0CCF0(OC3Ent::Face::FxName**);
namespace OC3Ent { namespace Face {
void FxFree(void*, int);
struct FxNames { FxName* data; int capacity; int size; ~FxNames() { FUN_00A0CCF0(&data); } };
// Destroys the linear link function and its arrays.
// FUNCTION: 0x00A10E50
FxLinearLinkFn::~FxLinearLinkFn() {}
} }
