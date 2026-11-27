#include "AmbientDialogEntry.h"
#include "CAmbientDialogManager.h"
#include "CGameObject.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "FloatyLayer.h"
#include "SoundManager.h"
#include "AnimBase.h"
#include "Conversation.h"

// The bank name reaches UnloadProject as the caller's temporary (a named ECString local would add a /GS buffer).
static __forceinline void UnloadBank(const ECBase::ECString& bank) { SoundManager::Get()->UnloadProject((void*)&bank, 0); }

// FUNCTION: 0x006FF020
void CAmbientDialogManager::EndEntry(unsigned int id, bool flag)
{
    AmbientDialogEntry* entry = *entries.Find(id);
    if (entry) {
        CGameObject* gameObject = g_clientExoApp->GetGameObjectById(entry->speaker);
        unsigned int floatyId = entry->floatyId;
        if (floatyId != 0xffffffff) {
            FloatyLayer::Get()->RemoveFloaty(floatyId);
            entry->floatyId = 0xffffffff;
        }
        if (gameObject) {
            CCObject* object = (CCObject*)gameObject->vf18();
            if (object) object->GetAnimation()->StopVoice(true, flag);
        }
        UnloadBank((const wchar_t*)entry->conversation->GetVOBank());
        CCCreature* creature = g_clientExoApp->GetCreatureById(id);
        if (creature) creature->SetLookAtTarget(-1, 1);
        unsigned int otherId = entry->conversation->otherId;
        creature = g_clientExoApp->GetCreatureById(otherId);
        if (creature) creature->SetLookAtTarget(-1, 1);
        entries.erase(id);
        Conversation* conversation = entry->conversation;
        if (conversation) {
            delete conversation;
            entry->conversation = 0;
        }
        delete entry;
    }
}
