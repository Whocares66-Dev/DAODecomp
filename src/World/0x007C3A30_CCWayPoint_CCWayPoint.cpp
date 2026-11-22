#include "LocString.h"
// The game string declaration above supplies the out-of-line VC8 string members.
#define wstring LibraryWideString
// Match SmartObject's concrete vtable entries, as in its constructor.
#define HasMember(args) HasMember(args); static const int HasMemberPureMarker
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "CGameObject.h"
#include "Messages/MessageObserver.h"
#undef wstring
#include <intrin.h>
#include "Gff4/TypeWord.h"

// Keep the overlapping declarations in the individual headers in separate scopes.
namespace ObserverHeader {
#include "Messages/Observer.h"
}
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
namespace HolderHeader {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}
// Slot 0x3c has the CCObject spelling in the waypoint vtable.
#define CreateVisualForEffect StartEffectVfx
#define Stub ServerEffectStub
#define vector ServerEffectVector
#include "SEffectsHolder.h"
#undef vector
#undef Stub
#undef CreateVisualForEffect

namespace ObservableHeader {
#include "Messages/Observable.h"
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase {
template<class K, class V, class P> class ECHashMap;
template<class K> struct ECHashParams;
}

class LocString;
class TlkString;
namespace ECBase { class ECString; }
namespace SmartData {
class NamedMemberLookup; class NoMemberLookup; class InternalStorage; class ObserverNotification;

template<> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const LocString&);
    ~Attribute();
    int pad[13];
};
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::wstring&);
    ~Attribute();
    int pad[10];
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObservableHeader::Messages::Observable {
    char storage[0x30];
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void* Set(void* value);
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* GetOwner();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
};
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void SetId(int unique);
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual int ReadFields(void*, void*, void*);
    virtual void GetDebugString(void*);
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
    virtual void QueueEffectAnimation(CGameEffect*);
    virtual void PlayAnimation(unsigned int);
    virtual int StartEffectVfx(void*);
    virtual int CreateVisual(int, int, int, int, int);
    virtual void RemoveVfx(int, int);
    virtual void ApplyCameraShake(void*);
    virtual void SetAnimationPaused(unsigned char);
    virtual void SetFadeScale(float);
    virtual int GetAnimation();
    virtual int GetModelLodLevel();
    virtual unsigned char IsNotDeathblowing();
    virtual int IsActive();
    CCObject(int a, unsigned int b);
    char effectsStorage[0x134];
    unsigned char visible;
    char pad0[0x440 - 0x1ad];
};

typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> MapNoteAttr;
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IconAttr;

class CCWayPoint : public CCObject {
public:
    CCWayPoint(unsigned int objectId);
    virtual ~CCWayPoint();
    virtual void SaveToStruct(void*);
    int hasMapNote;
    int mapNoteEnabled;
    int mapNoteType;
    MapNoteAttr mapNote;
    IconAttr icon;
};

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
__forceinline void Register(Attr* attr, void* member, const wchar_t* name) {
    std::wstring a(name);
    const wchar_t* data = a.c_str();
    unsigned int h = Crc32Wide((void*)data, a.size);
    attr->AddMember(h, member);
    attr->SetMemberName(&a, h);
}
// FUNCTION: 0x007C3A30
CCWayPoint::CCWayPoint(unsigned int objectId)
    : CCObject(0xd, objectId), mapNote(LocString()), icon(std::wstring())
{
    visible = 0;
    hasMapNote = 0;
    mapNoteEnabled = 0;
    mapNoteType = 0;
    Register(this, &mapNote, L"MapNote");
    Register(this, &icon, L"Icon");
}
