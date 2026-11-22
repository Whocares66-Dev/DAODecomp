// Candidate for 0x007E8600 CProjectile::~CProjectile.

// AttackRecordList's legacy string declaration is not used by this destructor.
#define wstring AttackRecordWString
#include "AttackRecordList.h"  // verified class header (tools/adopt.py)
#undef wstring
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
struct SoundEventInstance {
    ~SoundEventInstance();
};

struct ProjectileEvent {
    virtual void Release(int how);
};

namespace ECBase {
template<class T> struct ECDynArray {
    void DeleteAllVirtual(unsigned char freeStorage);
};
}
struct unk_ptr;

void operator_delete(void* p);

// stand-in bases of CCObject, at the offsets of their vftables
struct Base0 { virtual ~Base0(); char pad[0x18 - 4]; };
namespace SmartData {
struct SmartObject : Messages::MessageObserver {
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
};
}
typedef SmartData::SmartObject Base18;
namespace ECBase { template<class K, class V, class P> struct ECHashMap {}; template<class T> struct ECHashParams {}; }
namespace SmartData { struct IAttribute; struct NamedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {}; template<class A, class B, class C, class D> struct Attribute { virtual void FindMember(); virtual ~Attribute(); }; }
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Base34;
struct Base38 { virtual ~Base38(); char pad[0x38 - 4]; };
struct Base70 { virtual ~Base70(); };

class CCObject : public Base0, public Base18, public Base34, public Base38, public Base70 {
public:
    virtual ~CCObject();
    char pad0[0x440 - 0x74];
};

class CProjectile : public CCObject {
public:
    virtual ~CProjectile();
    char pad1[0x484 - 0x440];
    void* flyingSound;
    AttackRecordList records;
    std::vector<void*> reportedObjects;
    char pad2[0x4f4 - 0x4a4];
    ProjectileEvent* impactEvent;
    std::vector<void*> onHitEvents;
    int ReleaseModelAndEffects();
};

#pragma inline_depth(1)
// FUNCTION: 0x007E8600
CProjectile::~CProjectile()
{
    SoundEventInstance* sound = (SoundEventInstance*)flyingSound;
    if (sound != 0) {
        sound->~SoundEventInstance();
        operator_delete(sound);
        flyingSound = 0;
    }
    if (impactEvent != 0) {
        impactEvent->Release(1);
        impactEvent = 0;
    }
    ((ECBase::ECDynArray<unk_ptr>*)&onHitEvents)->DeleteAllVirtual(0);
    ReleaseModelAndEffects();
}
