#include "CCObject.h"
#include "SmartData/Attribute.h"
// Supplement the header's missing static helper declaration, as defined in
// src/Game/0x0079F410_CGameEffect_SetCreatorFromObjectId.cpp.
// This adds no data or virtual slots to the verified class layout.
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"




namespace Lod {
unsigned char __cdecl IsModelLevelAtMost2(void* object);
}




// FUNCTION: 0x00696DE0
unsigned char CCObject::OnAnimEventVFXInstant(void*eventRecord)
{
    ECBase::ECString s(*(const wchar_t**)((char*)eventRecord + 0x1c));
    int value = ((ECBase::ECString*)&s)->WideToLongSigned();
    if (value != 0) {
        if (Lod::IsModelLevelAtMost2(this)) {
            CGameEffect* effect = new CGameEffect(4);
            if (effect != 0) {
                effect->durationType = 1;
                effect->SetInteger(0, value);
                effect->duration = 0;
                int creatorId = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 4))->Get();
                CGameEffect::SetCreatorFromObjectId(effect, creatorId);
                ((SEffectsHolder*)((char*)this + 0x70))->AddEffect(effect);
                return 1;
            }
        }
    }
    return 0;
}
