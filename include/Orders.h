#pragma once
// Orders: free functions (no this, no vftable, no RTTI) that issue creature orders. Signatures and conventions from the
// matched definitions (src/*/0x007F6370..0x007F6690): OrderReceived is cdecl, the others stdcall.
#include "Math/Vector4f.h"
class CCObject;

namespace Orders {
void OrderReceived(CCObject* object, unsigned int order);                                           // 0x007F6370
void __stdcall Attack(int targetId, void* target);                                                  // 0x007F6410
void __stdcall Talk(int creatureId, int targetId, int extra);                                       // 0x007F64C0
void __stdcall UseObject(int a, int b, unsigned short c);                                           // 0x007F6550
void __stdcall UseAbility(unsigned int row, unsigned int creatureId, unsigned int itemId, void* target, Math::Vector4f* vec);  // 0x007F6690
}
