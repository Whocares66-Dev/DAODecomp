// Candidate for 0x0079B550 CCTriggerAudioVolume::CCTriggerAudioVolume.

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
    CCTriggerAudioReverb();
    int pad[(0x530 - 0x510) / 4];
};

template <class T>
class FixedArray {
public:
    FixedArray(unsigned int count);
    int pad[4];
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    CCTriggerAudioVolume();
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a1, void* a2, void* a3);
    virtual ~CCTriggerAudioVolume();
    float unk530;
    float unk534;
    int unk538[4];
};

// FUNCTION: 0x0079B550
CCTriggerAudioVolume::CCTriggerAudioVolume()
{
    unk530 = 0.0f;
    ((FixedArray<unsigned int>*)unk538)->FixedArray<unsigned int>::FixedArray(0);
    unk534 = 4.0f;
}
