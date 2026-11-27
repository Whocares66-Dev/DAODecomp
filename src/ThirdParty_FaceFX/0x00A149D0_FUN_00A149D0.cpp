#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxNamedObject.h"
#include <stddef.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
}}
// Allocates and initializes a bone.
// FUNCTION: 0x00A149D0
OC3Ent::Face::FxBone* FUN_00A149D0_impl() { return new OC3Ent::Face::FxBone; }


