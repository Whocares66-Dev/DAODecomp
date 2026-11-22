// These headers carry independent, incompatible legacy support declarations.
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#define vector EffectsVector
// The executable names this verified virtual slot StartEffectVfx.
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef vector
#include "Messages/MessageReceiver.h"
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver
#include "CGameObject.h"
#include "Gff4/TypeWord.h"
namespace EffectDeclarations {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}
template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string();

namespace ECBase {
template <class T> struct ECHashParams {};
template <class K, class V, class P> struct ECHashMap {};
}
namespace SmartData {
class IAttribute;
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember() {}
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrA;
class AttrB {
public:
    virtual void vfB();
    int pad[13];
};
class AttrHolder : public AttrA, public AttrB {
};
class SmartObject : public Messages::MessageObserver, public AttrHolder {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
};
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual void GetDebugString(void* outString);
    virtual void QueueEffectAnimation(CGameEffect* effect);
    virtual void PlayAnimation(unsigned int animId);
    virtual int StartEffectVfx(void* effect);
    virtual int CreateVisual(int a0, int a1, int a2, int a3, int a4);
    virtual void ApplyCameraShake(void* effect);
    virtual int GetModelLodLevel();
    virtual int IsActive();
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int event_id);
    virtual void* GetObjectTimer();
    int pad[(0x440 - sizeof(CGameObject) - sizeof(SmartData::SmartObject) - sizeof(SEffectsHolder)) / 4];
};

class CCTrigger : public CCObject {
public:
    CCTrigger();
    int pad[0xD0 / 4];
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a1, void* a2, void* a3);
    std::wstring reverbString;
    int priority;
    CCTriggerAudioReverb();
    virtual ~CCTriggerAudioReverb();
};
// FUNCTION: 0x0079B340
CCTriggerAudioReverb::CCTriggerAudioReverb() { priority = 0; }
