// Candidate for 0x006CBC20 GUI::GUITooltips::~GUITooltips

// Recovered dependency headers expose overlapping legacy declarations.
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"
#undef Messages
#include "Messages/MessageObserver.h"
#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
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
typedef Messages::Observable AttrBaseB;
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBaseB {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad[0xc0 - 0x28];
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
};
class GUITooltips : public GUIScene {
public:
    virtual ~GUITooltips();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unkC0, unkE8, unk110;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk138, unk148, unk158;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk168, unk178, unk188, unk198, unk1A8, unk1B8;
};
}
// FUNCTION: 0x007252B0
GUI::GUITooltips::~GUITooltips() {}
