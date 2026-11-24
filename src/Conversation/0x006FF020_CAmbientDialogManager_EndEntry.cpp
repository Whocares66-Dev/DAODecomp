#define DAO_ADOPT_AREA_LOAD_TYPES
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "AmbientDialogEntry.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#undef DAO_ADOPT_AREA_LOAD_TYPES
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)


class AmbientDialogEntry;
namespace stdext {
template<class K, class V> class hash_map {
public:
    unsigned int erase(const K& key);
};
}
namespace ECBase {
template<class K, class V> class ECHashMap : public stdext::hash_map<K,V> {
public:
    V& Find(const K& key);
};
}

namespace GUI {
class GUIFloatyLayer {
public:
    void RemoveFloaty(unsigned int* floatyId);
};
}
class FloatyLayer : public GUI::GUIFloatyLayer {
public:
    static FloatyLayer* Get();
};
class SoundManager {
public:
    static SoundManager* Get();
    unsigned char UnloadProject(const ECBase::ECString& name, unsigned char force);
};
class AnimBase {
public:
    bool StopVoice(bool deleteEmitter, bool cancelFade);
};

class CCObject;
class CCCreature {
public:
    void SetLookAtTarget(int id, int slot);
};
class CClientExoApp {
public:
    CGameObject* GetGameObjectById(unsigned int id);
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    const wchar_t* GetVOBank();
    ~Conversation();
    int pad0[0x2c / 4];
    unsigned int otherId;
};

void operator delete(void* p);

class CAmbientDialogManager {
public:
    void EndEntry(unsigned int id, bool flag);
    int unk0;
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry*> entries;
};

// The bank name reaches UnloadProject as the caller's temporary (a named ECString local would add a /GS buffer).
static __forceinline void UnloadBank(const ECBase::ECString& bank) { SoundManager::Get()->UnloadProject(bank, 0); }

// FUNCTION: 0x006FF020
void CAmbientDialogManager::EndEntry(unsigned int id, bool flag)
{
    AmbientDialogEntry* entry = entries.Find(id);
    if (entry) {
        CGameObject* gameObject = g_clientExoApp->GetGameObjectById(entry->speaker);
        unsigned int floatyId = entry->floatyId;
        if (floatyId != 0xffffffff) {
            FloatyLayer::Get()->RemoveFloaty((unsigned int*)floatyId);
            entry->floatyId = 0xffffffff;
        }
        if (gameObject) {
            CCObject* object = (CCObject*)gameObject->vf18();
            if (object) ((AnimBase*)((SEffectsHolder*)((char*)object + 0x70))->GetAnimation())->StopVoice(true, flag);
        }
        UnloadBank(entry->conversation->GetVOBank());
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
