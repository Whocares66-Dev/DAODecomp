namespace std {
class wstring {
public:
    wstring(const wchar_t* text);
    ~wstring();
    int pad0[7];
};
}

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
    unsigned char UnloadProject(const std::wstring& name, unsigned char force);
};
class AnimBase {
public:
    bool StopVoice(bool deleteEmitter, bool cancelFade);
};

class CCObject;
class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual CCObject* vf18();
    int pad4[27];
};
class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnimation();
};
class CCObject : public CGameObject, public SEffectsHolder {};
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
class AmbientDialogEntry {
public:
    ~AmbientDialogEntry();
    int unk0;
    unsigned int speaker;
    int unk8;
    Conversation* conversation;
    int pad10[4];
    unsigned int floatyId;
};
void operator delete(void* p);

class CAmbientDialogManager {
public:
    void EndEntry(unsigned int id, bool flag);
    int unk0;
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry*> entries;
};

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
            CCObject* object = gameObject->vf18();
            if (object) object->GetAnimation()->StopVoice(true, flag);
        }
        {
            std::wstring bank(entry->conversation->GetVOBank());
            SoundManager::Get()->UnloadProject(bank, 0);
        }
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
