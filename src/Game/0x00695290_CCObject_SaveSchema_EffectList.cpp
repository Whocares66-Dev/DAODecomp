#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CCObject.h"
// FUNCTION: 0x00695290
void __cdecl CCObject::SaveSchema_EffectList(void* schema, void* builder)
{
    EffectsHolder::AddEffectListField(schema, builder);
}
