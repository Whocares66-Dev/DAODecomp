#pragma once
// Orders (sizeof 1, empty class, no vftable, no RTTI): owned at
// GameModeController::field_0xAC (allocated via operator new(1) in 0x00641370).
// OrderReceived is a static __cdecl helper; Attack, Talk, UseObject, and
// UseAbility are __thiscall member functions (all callers load field_0xAC into
// ECX, though the bodies do not read `this`).
#include "Math/Vector4f.h"

class CCObject;
namespace ECBase
{
class ECString;
}

class Orders
{
  public:
    static void OrderReceived(CCObject *object, unsigned int order);         // 0x007F6370
    void Attack(int attackerId, int targetId);                               // 0x007F6410
    void Talk(int creatureId, int targetId, ECBase::ECString *conversation); // 0x007F64C0
    void UseObject(int creatureId, int targetId, unsigned short action);     // 0x007F6550
    void UseAbility(unsigned int abilityId, unsigned int creatureId, unsigned int itemId, unsigned int targetId,
                    Math::Vector4f *vec); // 0x007F6690
};
typedef char Orders_size[sizeof(Orders) == 1 ? 1 : -1];
