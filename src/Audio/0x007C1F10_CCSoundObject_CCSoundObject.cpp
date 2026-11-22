#include <string>
#include <intrin.h>
#include "Gff4/TypeWord.h"
#include "CGameObject.h"
// The sound object's table inherits both IAttribute implementations.
// Consume the header's pure specifiers without changing either slot.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// These headers carry different views of the same helper classes.
namespace ObserverHeader {
#include "Messages/Observer.h"
}
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}

#define Stub EffectListStub
#define std EffectContainers
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef std
#undef Stub
namespace EffectsHeader {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
}
extern unsigned char DAT_00B59404;
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: 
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
    int pad[(0x3C - sizeof(IAttribute) - sizeof(Messages::Observable)) / 4]; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual unsigned char LoadPlacementFromStruct(void*, int);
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
    CCObject(unsigned char kind, int id); virtual ~CCObject(); void SetVisible(unsigned char visible); int pad[(0x440 - sizeof(CGameObject) - sizeof(SmartData::SmartObject) - sizeof(SEffectsHolder)) / 4];
};
class SoundEventInstance;
class CCSoundObject : public CCObject {
public:
    virtual void SaveToStruct(void*);
    virtual int ReadFields(void*, void*, void*);
    CCSoundObject(int objectId); virtual ~CCSoundObject();
    SoundEventInstance* eventInstance;
    std::wstring sound; std::wstring reverbPreset;
    int pad2[(0x48C - 0x47C) / 4]; float maxDistanceMult;
    int pad3[(0x4A0 - 0x490) / 4];
    unsigned char active, playingAsked, inWorld, occludable, field_0x4a4;
};
// FUNCTION: 0x007C1F10
CCSoundObject::CCSoundObject(int objectId) : CCObject(DAT_00B59404, objectId)
{
    maxDistanceMult = 0.0f;
    eventInstance = 0;
    active = 1;
    playingAsked = 0;
    occludable = 1;
    field_0x4a4 = 0;
    inWorld = 0;
    SetVisible(1);
}
