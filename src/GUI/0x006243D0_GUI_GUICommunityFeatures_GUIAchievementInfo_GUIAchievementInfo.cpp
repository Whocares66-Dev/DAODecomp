// Candidate for 0x006243D0 GUI::GUICommunityFeatures::GUIAchievementInfo::~GUIAchievementInfo

#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"

// Standalone headers also describe bases owned by MessageObserver.h.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}
// Observable's private containers and partial observer view are independent.
#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std
namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class NoMemberLookup { public: int unused; };
class NamedMemberLookup { public: int unused; };
class InternalStorage { public: int unused; };
class ObserverNotification { public: int unused; };

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    char pad[0x10];
};

template<class L, class S, class N>
class Attribute<ECBase::ECString, L, S, N> {
public:
    ~Attribute();
    char pad[0x28];
};
}

namespace SmartData {
class IAttribute;
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}
namespace SmartData {
typedef Messages::Observable AttrBaseB;
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBaseB {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad[0x58 - 0x28];
};
}

namespace GUI {
namespace GUICommunityFeatures {
class GUIAchievementInfo : public SmartData::SmartObject {
public:
    virtual ~GUIAchievementInfo();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m68;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m78;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mA0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mC8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mF0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m118;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m140;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m168;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m178;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m188;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m198;
};
}
}

// FUNCTION: 0x006243D0
GUI::GUICommunityFeatures::GUIAchievementInfo::~GUIAchievementInfo()
{
}
