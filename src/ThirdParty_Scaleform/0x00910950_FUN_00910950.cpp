#include <windows.h>

// The standalone resource header describes the shorter resource layout.
namespace StandaloneResource {
#include "GFxResource.h"
}

// VC8's intrin.h and the SDK declare these with different pointer qualifiers.
#define _interlockedbittestandset vc8_intrin_bittestandset
#define _interlockedbittestandreset vc8_intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "GFxConstShapeCharacterDef.h"

// Forwards to the virtual function at slot 0x44 of the embedded object.
// FUNCTION: 0x00910950
void GFxConstShapeCharacterDef::f17()
{
    reinterpret_cast<GFxConstShapeCharacterDef*>(&shape)->f17();
}
