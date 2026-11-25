// Candidate for 0x007A01A0 EffectsManager::ApplyInteractiveMarker.

#include "CDataArrays.h"
#include "CClientOptions.h"
#include "EffectsManager.h"

#include "Stub.h"


extern CClientOptions* g_ClientOptions;


// FUNCTION: 0x007A01A0
int EffectsManager::ApplyInteractiveMarker(SEffectsHolder* holder, CGameEffect* effect)
{
    if (effect != 0) {
        ((CDataArrays*)effect)->SetInteger(0, 0x47b);
        char on = ((Stub*)((char*)g_ClientOptions + 0x1D8))->GetByte_0xC();
        if (on != 0) {
            return ApplyVisualEffect(holder, effect);
        }
        return 0;
    }
    return 1;
}
