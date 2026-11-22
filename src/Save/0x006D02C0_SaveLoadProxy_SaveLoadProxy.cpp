#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// MessageObserver.h supplies the receiver declaration used by its hierarchy.
// Keep the incompatible standalone declaration in a separate scope.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// ECString.h imports Win32 macros that would rename the virtual overrides.
#undef GetClassInfo
#undef RegisterClass

struct HeroInfo;
struct SaveFileInfo;

namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
template<class T> class ECDynArray;

}

namespace SmartData {
struct NamedMemberLookup { };
struct NoMemberLookup { };
struct IndexedPointerMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

class AttrSub {
public:
    virtual ~AttrSub();
};

class IAttribute;

template<class A, class B, class C, class D>
class Attribute {
public:
    int pad[4];
    ~Attribute();
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrSub {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad[0x58 - 0x24];
};
}

class SaveLoadProxy : public SmartData::SmartObject {
public:
    virtual ~SaveLoadProxy();
    void ClearSaves();
    void ClearHeroList();
    unsigned char savingAllowed;
    char pad58[3];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> savingEnabled;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextManualSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextAutoSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextQuickSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> nextPostCampaignSlot;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mode;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> strBC;
    char padBC[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> strE4;
    char padE4[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> str10C;
    char pad10C[0x18];
    SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> list134;
    char pad134[0xc];
    SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> list150;
    char pad150[0xc];
    float keyFrameSeconds;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> flag170;
};

// FUNCTION: 0x006D02C0
SaveLoadProxy::~SaveLoadProxy()
{
    ClearSaves();
    ClearHeroList();
}
