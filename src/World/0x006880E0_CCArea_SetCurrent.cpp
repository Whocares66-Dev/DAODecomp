#include "CCArea.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "SoundManager.h"
#include "MinimapRefreshOperation.h"
#include "TexManager/DDSResourceHelper.h"
#include "Stub.h"

// SAMEUNIT: the folded getter's body (0x00478290) is visible here: the caller's stack packing (the texture temporary's
// slot reused for the height) depends on it.
__declspec(noinline) float Stub::GetFloat_0xC() { return *(float*)((char*)this + 0xC); }

// FUNCTION: 0x006880E0
void CCArea::SetCurrent(bool current)
{
    if (current) {
        if (isCurrent != current) {
            CCParty* party = g_clientExoApp->GetParty();
            if (party != 0) {
                party->inventoryFullTelemetrySent = 0;
            }
        }
    }
    isCurrent = current;
    for (unsigned int i = 0; i < objectIds.size(); ++i) {
        CCObject* obj = g_clientExoApp->GetObjectById(objectIds[i]);
        if (obj != 0) {
            obj->RequestAILevelUpdate(current);
        }
    }
    if (current) {
        if (exploredMap != 0) {
            exploredMap->MakeCurrent();
            CCCreature* c = g_clientExoApp->GetControlledCreature();
            if (c != 0) {
                exploredMap->MarkPosition(&c->position.x);
            }
        }
        SoundManager::Get()->SetReverbPresets(&reverbPresets);
        ApplyReverbPreset(0.0f);
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            party->UpdatePortraitsForArea();
        }
        int height;
        ECBase::ECString* name = minimapAttribute.GetValueAddress();
        {
            minimapTexture = TexManager::TextureManager::Get()->Load(*name, 1, 0);
        }
        int width = TexManager::GetTextureWidth(*name);
        height = TexManager::GetTextureHeight(*name);
        // the attributes' values through the folded getter 0x00478290 (Stub::GetFloat_0xC)
        mapPixelsX = reinterpret_cast<Stub*>(&minimapWidth)->GetFloat_0xC() * (float)width;
        mapPixelsY = reinterpret_cast<Stub*>(&minimapHeight)->GetFloat_0xC() * (float)height;
        return;
    }
    minimapTexture = (Graphics::Texture*)0;
}
