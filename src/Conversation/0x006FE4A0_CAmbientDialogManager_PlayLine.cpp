#define STDWSTRING_GS_BUFFER
#define LOCSTRING_GETTEXT_VOID
#include "LocString.h"

namespace ECBase {
class ECString : public std::wstring {
public:
    using std::wstring::operator=;
    void Assign(const wchar_t* s);
};
}

class Conversation {
public:
    const wchar_t* GetVOBank();
    LocString GetLineLocString(unsigned int line);
    bool IsLineNoVOIngame(unsigned int lineIndex);
    static void BuildVoiceOverName(int lineStrref, const std::wstring& bankName, std::wstring* outEventPath, std::wstring* outLineName);
};

class ConversationLine {
public:
    int GetAnimation(unsigned int index);
    bool GetRevertAnim(unsigned int index);
};

class Stub {
public:
    static bool ReturnFalse();
    std::wstring GetString_0x0();
};

class EngineServices {
public:
    static void* GetLog();
};

class ECLog {
public:
    static void Log(void* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

class SoundManager {
public:
    static SoundManager* Get();
    bool LoadProject(void* name, bool precache);
};

class Resources;
namespace FacialAnimation {
class FacialAnimationManager {
public:
    virtual ~FacialAnimationManager();
    virtual void GetMemoryFootprint();
    virtual bool Initialize();
    virtual bool Shutdown();
    virtual void* GetBlueprint(void*, bool);
    virtual bool UnloadBlueprintsOf(void*);
    virtual bool UnloadBlueprint(void*);
    virtual bool LoadAnimSetFromHandle(ECBase::ECString*, Resources*);
    static FacialAnimationManager* Get();
};
}

namespace GUI {
class GUIFloatyLayer {
public:
    void RemoveFloaty(unsigned int* floatyId);
    int AddMessageFloaty(void* object, void* text, int style, unsigned int colour, float duration);
};
}

class FloatyLayer {
public:
    static FloatyLayer* Get();
};

#include "CGameObject.h"
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IdAttribute;

class CClientOptions {
public:
    int pad0[0x78/4];
    IdAttribute unk78;
};
extern CClientOptions* g_ClientOptions;

class AnimBase;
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

class CCCreature {
public:
    int pad0[0x70/4];
    SEffectsHolder effects;
    int pad74[(0x870-0x74)/4];
    std::wstring reverbPreset;
    void SetLookAtTarget(int id, int slot);
};

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class AnimBase {
public:
    bool HasVoice();
    bool PlayVoice(const std::wstring& faceAnim, const std::wstring& faceGroup, const std::wstring& eventName, bool faceSync, bool keepPrevious, std::wstring* reverbPreset);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    bool IsCapturingMovie();
};

#include "AmbientDialogEntry.h"

// the game object returned by CClientExoApp::GetGameObjectById: its vtable as far as PlayLine calls it
class CCObject : public CGameObject {
public:
    virtual void vf74(); virtual void vf78();
    virtual void vf7C(); virtual void vf80(); virtual void vf84(); virtual void vf88();
    virtual void vf8C(); virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual void vf9C(); virtual void vfA0(); virtual void vfA4(); virtual void vfA8();
    virtual void vfAC();
    virtual void Play(int anim, float a, float b, bool c);
    int pad18[(0xb8-0x18)/4];
    std::wstring unkB8;
};

class CAmbientDialogManager {
public:
    bool PlayLine(void* entry);
};

// the characters of a std::wstring (VC8 layout: buffer at +4, capacity at +0x18)
__forceinline const wchar_t* WChars(const void* ws)
{
    const int* w = (const int*)ws;
    if ((unsigned int)w[6] >= 8) {
        return (const wchar_t*)w[1];
    }
    return (const wchar_t*)(w + 1);
}

// FUNCTION: 0x006FE4A0
bool CAmbientDialogManager::PlayLine(void* entryArg)
{
    static float s_lineDelay = 7.0f;
    AmbientDialogEntry* entry = (AmbientDialogEntry*)entryArg;
    if (entry == 0) {
        return false;
    }
    if (!entry->IsReady()) {
        return false;
    }
    entry->timer = s_lineDelay;
    entry->armed = false;
    CGameObject* object = g_clientExoApp->GetGameObjectById(entry->speaker);
    if (object == 0) {
        return true;
    }
    CCObject* speakerObject = (CCObject*)object->vf18();
    if (speakerObject == 0) {
        return true;
    }
    LocString line = entry->conversation->GetLineLocString(entry->line);
    std::wstring bank(entry->conversation->GetVOBank());
    if (Stub::ReturnFalse()) {
        
        ECLog::Log(EngineServices::GetLog(), L".\\cambientdialogmanager.cpp", 0x19d, 0x2b,
                   L"RESREF: %ls AMBIENT_STATEMENT (%ls): %ls",
                   WChars(&reinterpret_cast<Stub*>(entry->conversation)->GetString_0x0()), WChars(&speakerObject->unkB8), WChars(line.GetText()));
    }
    ECBase::ECString name;
    std::wstring lineName;
    std::wstring eventPath;
    if (!entry->projectLoaded) {
        SoundManager::Get()->LoadProject(&bank, false);
        entry->projectLoaded = true;
    }
    name.Assign(entry->conversation->GetVOBank());
    Conversation::BuildVoiceOverName(line.stringId, bank, &eventPath, &lineName);
    name = lineName;
    CCCreature* creature = g_clientExoApp->GetCreatureById(entry->speaker);
    if (creature != 0) {
        AnimBase* anim = creature->effects.GetAnimation();
        if (!entry->conversation->IsLineNoVOIngame(entry->line)) {
            if (entry->faceResource.resource != 0) {
                FacialAnimation::FacialAnimationManager::Get()->LoadAnimSetFromHandle(&name, &entry->faceResource);
            }
            if (anim->PlayVoice(name, lineName, eventPath, !EclipseGame::Get()->IsCapturingMovie(), true, &creature->reverbPreset)) {
                entry->timer = 2.0f;
            }
        }
        if (anim->HasVoice()) {
            if (g_ClientOptions->unk78.Get() <= 1) {
                goto LAB_skipFloaty;
            }
        }
        ((GUI::GUIFloatyLayer*)FloatyLayer::Get())->RemoveFloaty((unsigned int*)entry->floatyId);
        entry->floatyId = ((GUI::GUIFloatyLayer*)FloatyLayer::Get())->AddMessageFloaty(speakerObject, line.GetText(), 3, 0xffffff, 0.0f);
    }
LAB_skipFloaty:
    int anim2 = ((ConversationLine*)entry->conversation)->GetAnimation(entry->line);
    if (anim2 != -1) {
        speakerObject->Play(anim2, 1.0f, -2.0f, true);
    }
    entry->revertAnim = ((ConversationLine*)entry->conversation)->GetRevertAnim(entry->line);
    if (entry->speaker != entry->listener) {
        CCCreature* c5 = g_clientExoApp->GetCreatureById(entry->listener);
        if (c5 != 0 && creature != 0) {
            creature->SetLookAtTarget(((IdAttribute*)((char*)c5 + 4))->Get(), 1);
            c5->SetLookAtTarget(((IdAttribute*)((char*)creature + 4))->Get(), 1);
        }
    }
    return true;
}


