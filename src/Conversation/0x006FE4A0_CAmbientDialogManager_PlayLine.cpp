#include "CClientExoApp.h"
#define LOCSTRING_GETTEXT_VOID
#include "LocString.h"

// Keep the shared LocString VC8 string declaration separate from the STL
// implementation dependencies brought in by the verified ECString header.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define std NativeStd
#include "ECBase/ECString.h"
#undef std
#include "SEffectsHolder.h"

class Conversation
{
  public:
    const wchar_t *GetVOBank();
    LocString GetLineLocString(unsigned int line);
    bool IsLineNoVOIngame(unsigned int lineIndex);
    static void BuildVoiceOverName(int lineStrref, const ECBase::ECString &bankName, ECBase::ECString *outEventPath,
                                   ECBase::ECString *outLineName);
};

class ConversationLine
{
  public:
    int GetAnimation(unsigned int index);
    bool GetRevertAnim(unsigned int index);
};

class ConversationDebug
{
  public:
    static bool ReturnFalse();
    ECBase::ECString GetString_0x0();
};

namespace EngineServices
{
void *GetLog();
}

namespace ECLog
{
void Log(void *log, const wchar_t *file, int line, unsigned short level, const wchar_t *fmt, ...);
}

class Resources;
namespace FacialAnimation
{
class FacialAnimationManager
{
  public:
    virtual ~FacialAnimationManager();
    virtual void GetMemoryFootprint();
    virtual bool Initialize();
    virtual bool Shutdown();
    virtual void *GetBlueprint(void *, bool);
    virtual bool UnloadBlueprintsOf(void *);
    virtual bool UnloadBlueprint(void *);
    virtual bool LoadAnimSetFromHandle(ECBase::ECString *, Resources *);
    static FacialAnimationManager *Get();
};
} // namespace FacialAnimation

namespace GUI
{
class GUIFloatyLayer
{
  public:
    void RemoveFloaty(unsigned int *floatyId);
    int AddMessageFloaty(void *object, void *text, int style, unsigned int colour, float duration);
};
} // namespace GUI

class FloatyLayer
{
  public:
    static FloatyLayer *Get();
};

#include "CGameObject.h"
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    IdAttribute;

class CClientOptions
{
  public:
    int pad0[0x78 / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        unk78;
};
extern CClientOptions *g_ClientOptions;

class AnimBase;
class CCCreature
{
  public:
    int pad0[0x870 / 4];
    ECBase::ECString reverbPreset;
    void SetLookAtTarget(int id, int slot);
};

extern CClientExoApp *g_clientExoApp;

#include "AnimBase.h"

#include "EclipseGame.h"

#define DAO_ADOPT_AREA_LOAD_TYPES
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "AmbientDialogEntry.h"
#include "SoundManager.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#undef DAO_ADOPT_AREA_LOAD_TYPES

// the game object returned by CClientExoApp::GetGameObjectById: its vtable as
// far as PlayLine calls it
class CCObject : public CGameObject
{
  public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void Play(int anim, float a, float b, bool c);
    int pad18[(0xb8 - 0x18) / 4];
    ECBase::ECString unkB8;
};

class CAmbientDialogManager
{
  public:
    bool PlayLine(void *entry);
};

// the characters of a ECBase::ECString (VC8 layout: buffer at +4, capacity at
// +0x18)
__forceinline const wchar_t *WChars(const void *ws)
{
    const int *w = (const int *)ws;
    if ((unsigned int)w[6] >= 8)
    {
        return (const wchar_t *)w[1];
    }
    return (const wchar_t *)(w + 1);
}

// FUNCTION: 0x006FE4A0
bool CAmbientDialogManager::PlayLine(void *entryArg)
{
    static float s_lineDelay = 7.0f;
    AmbientDialogEntry *entry = (AmbientDialogEntry *)entryArg;
    if (entry == 0)
    {
        return false;
    }
    if (!entry->IsReady())
    {
        return false;
    }
    entry->timer = s_lineDelay;
    entry->armed = false;
    CGameObject *object = g_clientExoApp->GetGameObjectById(entry->speaker);
    if (object == 0)
    {
        return true;
    }
    CCObject *speakerObject = (CCObject *)object->AsObject();
    if (speakerObject == 0)
    {
        return true;
    }
    LocString line = entry->conversation->GetLineLocString(entry->line);
    ECBase::ECString bank(entry->conversation->GetVOBank());
    if (ConversationDebug::ReturnFalse())
    {

        ECLog::Log(EngineServices::GetLog(), L".\\cambientdialogmanager.cpp", 0x19d, 0x2b,
                   L"RESREF: %ls AMBIENT_STATEMENT (%ls): %ls",
                   WChars(&reinterpret_cast<ConversationDebug *>(entry->conversation)->GetString_0x0()),
                   WChars(&speakerObject->unkB8), WChars(line.GetText()));
    }
    ECBase::ECString name;
    ECBase::ECString lineName;
    ECBase::ECString eventPath;
    if (!entry->projectLoaded)
    {
        SoundManager::Get()->LoadProject(&bank, false);
        entry->projectLoaded = true;
    }
    ((ECBase::ECString *)&name)->Assign(entry->conversation->GetVOBank());
    Conversation::BuildVoiceOverName(line.stringId, bank, &eventPath, &lineName);
    name = lineName;
    CCCreature *creature = g_clientExoApp->GetCreatureById(entry->speaker);
    if (creature != 0)
    {
        AnimBase *anim = (AnimBase *)((SEffectsHolder *)((char *)creature + 0x70))->GetAnimation();
        if (!entry->conversation->IsLineNoVOIngame(entry->line))
        {
            if (entry->faceResource.resource != 0)
            {
                FacialAnimation::FacialAnimationManager::Get()->LoadAnimSetFromHandle((ECBase::ECString *)&name,
                                                                                      &entry->faceResource);
            }
            if (anim->PlayVoice(name, lineName, eventPath, !(unsigned char)EclipseGame::Get()->IsCapturingMovie(), true,
                                &creature->reverbPreset))
            {
                entry->timer = 2.0f;
            }
        }
        if (anim->HasVoice())
        {
            if (g_ClientOptions->unk78.Get() <= 1)
            {
                goto LAB_skipFloaty;
            }
        }
        ((GUI::GUIFloatyLayer *)FloatyLayer::Get())->RemoveFloaty((unsigned int *)entry->floatyId);
        entry->floatyId = ((GUI::GUIFloatyLayer *)FloatyLayer::Get())
                              ->AddMessageFloaty(speakerObject, line.GetText(), 3, 0xffffff, 0.0f);
    }
LAB_skipFloaty:
    int anim2 = ((ConversationLine *)entry->conversation)->GetAnimation(entry->line);
    if (anim2 != -1)
    {
        speakerObject->Play(anim2, 1.0f, -2.0f, true);
    }
    entry->revertAnim = ((ConversationLine *)entry->conversation)->GetRevertAnim(entry->line);
    if (entry->speaker != entry->listener)
    {
        CCCreature *c5 = g_clientExoApp->GetCreatureById(entry->listener);
        if (c5 != 0 && creature != 0)
        {
            creature->SetLookAtTarget(((IdAttribute *)((char *)c5 + 4))->Get(), 1);
            c5->SetLookAtTarget(((IdAttribute *)((char *)creature + 4))->Get(), 1);
        }
    }
    return true;
}
