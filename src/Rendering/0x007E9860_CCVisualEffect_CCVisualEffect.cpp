// The consolidated headers still carry independent dependency declarations.
#include <vector>
#include <hash_map>
#define vector EffectsVector
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef vector
#define Stub AttributeStub
// These inherited entries have concrete implementations in IAttribute.cpp.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureMarker
#define GetMemberId(arg) GetMemberId(arg); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#undef Stub
#define vector ObservableVector
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef vector
#define vector ObserverVector
#define Observable ObservedObservable
#include "Messages/Observer.h"
#undef Observable
#undef vector
#define Observer MessageObserverObserver
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
#undef Observer
#include "Messages/MessageReceiver.h"
#include "CGameObject.h"
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup;
// The hash-map policy has the attribute/observable layout used by SmartObject.
template<class K, class V, class P> class Attribute<ECBase::ECHashMap<K, V, P>, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void* CreateMemberIterator();
    int pad[12];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); };
}
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder { public: CCObject(int, unsigned int); ~CCObject(); bool CreateAnimBase(int);
    virtual void SaveToStruct(void*);
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual int ReadFields(void*, void*, void*);
    virtual void GetDebugString(void*);
    virtual void QueueEffectAnimation(CGameEffect*);
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int);
    virtual int StartEffectVfx(void*);
    virtual int CreateVisual(int, int, int, int, int);
    virtual void ApplyCameraShake(void*);
    virtual int GetModelLodLevel();
    virtual int IsActive();
    int pad[242]; };
class SoundEventInstance;
class CCVisualEffect : public CCObject { public: CCVisualEffect(unsigned int); virtual ~CCVisualEffect(); unsigned char crustBound; int phase; int placement; int row; unsigned int owner; unsigned int crustTarget; SoundEventInstance* durationSound; };
// FUNCTION: 0x007E9860
CCVisualEffect::CCVisualEffect(unsigned int ownerId) : CCObject(0x12, ownerId), owner(ownerId), crustTarget(-1)
{
    crustBound = 0;
    row = 0;
    phase = 0;
    durationSound = 0;
    CreateAnimBase(0x10);
}
