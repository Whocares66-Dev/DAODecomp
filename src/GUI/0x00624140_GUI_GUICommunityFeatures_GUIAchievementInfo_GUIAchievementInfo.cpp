// Candidate for 0x00624140 GUI::GUICommunityFeatures::GUIAchievementInfo::GUIAchievementInfo

#define throw(spec)
#include "ECBase/ECString.h"
#undef throw
#undef GetClassInfo
#undef RegisterClass
// These independently verified headers contain incompatible dependency declarations.
// Keep the auxiliary declarations scoped to their originating header.
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"
namespace ObserverHeader {
#include "Messages/Observer.h"
}
#define Observer ObservableHeaderObserver
#define vector ObservableHeaderVector
#include "Messages/Observable.h"
#undef vector
#undef Observer
namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace OnlineFeatures {
class Achievement {
public:
    Achievement();
    ~Achievement();
    char pad[0x124];
};
}

namespace SmartData {
class NoMemberLookup { public: int unused; };
class NamedMemberLookup { public: int unused; };
class InternalStorage { public: int unused; };
class ObserverNotification { public: int unused; };

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& value) throw();
    virtual ~Attribute() {}
    char pad[0xc];
};

template<class L, class S, class N>
class Attribute<ECBase::ECString, L, S, N> {
public:
    Attribute(const std::wstring& value);
    ~Attribute();
    char pad[0x28];
};
}

namespace SmartData {
class IAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}
namespace SmartData {
typedef Messages::Observable AttrBaseB;
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBaseB {
public:
    SmartObject();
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
    GUIAchievementInfo();
    virtual ~GUIAchievementInfo();
    void Init(OnlineFeatures::Achievement* a);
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

#pragma inline_depth(0)
// FUNCTION: 0x00624140
GUI::GUICommunityFeatures::GUIAchievementInfo::GUIAchievementInfo()
    : m58(0), m68(0), m78(std::wstring()), mA0(std::wstring()),
      mC8(std::wstring()), mF0(std::wstring()), m118(std::wstring()), m140(std::wstring()),
      m168(false), m178(false), m188(false), m198(false)
{
    OnlineFeatures::Achievement a;
    Init(&a);
}

