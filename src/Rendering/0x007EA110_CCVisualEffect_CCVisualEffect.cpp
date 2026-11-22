#include "Messages/MessageObserver.h"
// The standalone headers recover different versions of the embedded dependencies.
#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages
#include "CGameObject.h"
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"
#undef Messages
// These inherited implementations are concrete in the visual-effect table.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define NotifyObservers() NotifyObservers(); static const int notifyPureSpecifier
#define GetTypeTag() GetTypeTag(); static const int typeTagPureSpecifier
#define SetFromAttribute(arg) SetFromAttribute(arg); static const int setAttributePureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#undef NotifyObservers
#undef GetTypeTag
#undef SetFromAttribute
#define Stub EffectsHolderStub
#define std EffectsHolderContainers
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef std
#undef Stub

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual void* CreateMemberIterator();
    char memberStorage[48];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); };
}
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder { public:
    virtual ~CCObject();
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
    char objectStorage[968]; };
class SoundEventInstance { public: ~SoundEventInstance(); };
class ECMemory { public: static void operator_delete(void*); };
class CCVisualEffect : public CCObject { public: virtual ~CCVisualEffect(); void UnloadModel(); unsigned char crustBound; int phase; int placement; int row; unsigned int owner; unsigned int crustTarget; SoundEventInstance* durationSound; };
// FUNCTION: 0x007EA110
CCVisualEffect::~CCVisualEffect() {
    UnloadModel();
    SoundEventInstance* snd = durationSound;
    if (snd != 0) {
        snd->~SoundEventInstance();
        ECMemory::operator_delete(snd);
        durationSound = 0;
    }
}
