// Candidate for 0x0079B2C0 CCTriggerAreaTransition::CCTriggerAreaTransition.

#include "CGameObject.h"
// SmartObject's vtable uses the base definitions of these two methods.
// Keep their signatures and absorb the pure specifiers as in SmartObject's constructors.
#define HasMember(args) HasMember(args); static const int HasMemberPureMarker
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

#include <intrin.h>
#include "Gff4/TypeWord.h"

// These standalone headers carry overlapping declarations of their dependencies.
namespace EffectsHolderDeclarations {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}

namespace ObserverDeclarations {
#include "Messages/Observer.h"
}

namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}

// The CCObject implementation identifies the effect visual slot by this name.
#define CreateVisualForEffect StartEffectVfx
#define Stub EffectListStub
#define std ServerEffectContainers
#include "SEffectsHolder.h"
#undef std
#undef Stub
#undef CreateVisualForEffect

// Observable.h supplies a smaller declaration of its observer pointer target.
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

namespace ECBase {
template<class K> struct ECHashParams : stdext::hash_compare<K> {};
template<class K, class V, class P> class ECHashMap : public stdext::hash_map<K, V, P> {
    int unk28, unk2c;
};
}

namespace SmartData {
class NamedMemberLookup;
typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > MemberMap;

template<>
class Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    MemberMap members;
};

class SmartObject : public Messages::MessageObserver,
                    public Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    CCObject();
    virtual ~CCObject();
    virtual void SetId(int id);
    virtual EffectList* vf04();
    virtual unsigned char LoadPlacementFromStruct(void* data, int b);
    virtual void GetDebugString(void* outString);
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int eventId);
    virtual void* GetObjectTimer();
    virtual void QueueEffectAnimation(CGameEffect* effect);
    virtual void PlayAnimation(unsigned int animId);
    virtual int StartEffectVfx(void* effect);
    virtual int CreateVisual(int a0, int a1, int a2, int a3, int a4);
    virtual void ApplyCameraShake(void* effect);
    virtual int GetModelLodLevel();
    virtual int IsActive();
    virtual void RemoveVfx(int handle, int immediate);
    virtual void SetAnimationPaused(unsigned char paused);
    virtual unsigned char IsNotDeathblowing();
    virtual void SetFadeScale(float value);
    virtual int GetAnimation();
    char objectData[0x3d0 - sizeof(SEffectsHolder)];
};

class CCTrigger : public CCObject {
public:
    CCTrigger();
    virtual ~CCTrigger();
    int pad0[(0x510 - 0x440) / 4];
};

class CCTriggerAreaTransition : public CCTrigger {
public:
    CCTriggerAreaTransition();
    virtual ~CCTriggerAreaTransition();
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a, void* b, void* c);
    unsigned short loadScreenId;
};

// FUNCTION: 0x0079B2C0
CCTriggerAreaTransition::CCTriggerAreaTransition()
{
    this->loadScreenId = 0;
}
