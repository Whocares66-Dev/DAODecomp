// Candidate for 0x006CBC20 HeroInfo::~HeroInfo

#include "Messages/MessageObserver.h"
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <xstring>
#pragma push_macro("throw")
// Preserve the game's opaque, out-of-line wide-string destructor and EH states.
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"
#undef throw

// Windows API aliases must not rename the messaging virtual overrides.
#undef GetClassInfo
#undef RegisterClass

// These verified headers contain independent, incompatible definitions of the
// messaging support types. Keep their declarations in separate scopes.
namespace ObservableHeader {
#include "Messages/Observable.h"
}
namespace ObserverHeader {
#include "Messages/Observer.h"
}
namespace MessageReceiverHeader {
#include "Messages/MessageReceiver.h"
}
namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
class TlkString { public: int u; };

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
class Attribute<TlkString, L, S, N> {
public:
    ~Attribute();
    char pad[0x34];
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
typedef ObservableHeader::Messages::Observable AttrBaseB;
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBaseB {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad[0x60 - 0x28];
};
}

class HeroInfo : public SmartData::SmartObject {
public:
    virtual ~HeroInfo();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m60;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m70;
    std::wstring m98;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mB4;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mE8;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mF8;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m12C;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m160;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m194;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m1BC;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m1E4;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m20C;
};

#pragma inline_depth(0)
// FUNCTION: 0x006CBC20
HeroInfo::~HeroInfo()
{
}
