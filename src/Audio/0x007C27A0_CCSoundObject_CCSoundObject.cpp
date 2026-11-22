#include <string>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
#include <intrin.h>
#include "Gff4/TypeWord.h"
#include "Messages/MessageObserver.h"
// Other matched SmartObject constructors inherit these two concrete methods.
// Turn the incorrect pure specifiers into static constants without changing layout.
#define HasMember(arg) HasMember(arg); static const int unusedPureHasMember
#define GetMemberId(arg) GetMemberId(arg); static const int unusedPureGetMemberId
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "CGameObject.h"

// These headers carry different declarations for their dependencies.
// Isolate the alternate views while keeping the base classes used below.
namespace ObserverDetails {
#include "Messages/Observer.h"
}
namespace ReceiverDetails {
#include "Messages/MessageReceiver.h"
}
namespace EffectDetails {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}

#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std

#define std EffectContainers
#define Stub EffectListBase
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef Stub
#undef std
extern unsigned char DAT_00B59404;

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {

class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    char padObservable[48];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}



class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void SetId(int id);
    virtual int vf18();
    virtual void* AsEffectsHolder();
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual void GetDebugString(void*);

    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
    virtual int StartEffectVfx(void*);
    virtual int CreateVisual(int, int, int, int, int);
    virtual void ApplyCameraShake(void*);
    virtual int GetModelLodLevel();
    virtual int IsActive();
    virtual unsigned int Get();
    virtual void PlayAnimation(unsigned int animId);
    virtual void QueueEffectAnimation(CGameEffect* effect);
    CCObject(unsigned char kind, int id); virtual ~CCObject(); void SetVisible(unsigned char visible); int pad[(0x440-sizeof(CGameObject)-sizeof(SmartData::SmartObject)-sizeof(SEffectsHolder))/4];
};

class SoundEventInstance {
public:
    void Stop(unsigned char immediate);
    ~SoundEventInstance();
};

void RemoveFromArea();
void operator_delete(void* p);

class CCSoundObject : public CCObject {
public:
    CCSoundObject(int objectId);
    virtual void SaveToStruct(void*);
    virtual int ReadFields(void*, void*, void*);
    virtual ~CCSoundObject();
    void RemoveFromArea();
    SoundEventInstance* eventInstance;
    std::wstring sound;
    std::wstring reverbPreset;
    int pad2[(0x48C - 0x47C) / 4];
    float maxDistanceMult;
    int pad3[(0x4A0 - 0x490) / 4];
    unsigned char active;
    unsigned char playingAsked;
    unsigned char inWorld;
    unsigned char occludable;
    unsigned char field_0x4a4;
};

// FUNCTION: 0x007C27A0
CCSoundObject::~CCSoundObject()
{
    RemoveFromArea();
    if (eventInstance != 0) {
        eventInstance->Stop(0);
        SoundEventInstance* p = eventInstance;
        if (p != 0) {
            p->~SoundEventInstance();
            operator_delete(p);
            eventInstance = 0;
        }
    }
}


