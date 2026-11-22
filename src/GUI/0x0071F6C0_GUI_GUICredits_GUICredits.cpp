// Candidate for 0x0071F6C0 GUI::GUICredits::~GUICredits.

// The standalone base headers describe the same subobjects with different types.
namespace StandaloneBases {
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}

#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include <string>

extern template __declspec(noinline) std::wstring::~basic_string();

typedef char ReceiverSizeCheck[sizeof(StandaloneBases::Messages::MessageReceiver) == sizeof(Messages::MessageReceiver) ? 1 : -1];
typedef char ObserverSizeCheck[sizeof(StandaloneBases::Messages::Observer) == sizeof(Messages::Observer) ? 1 : -1];

namespace ECBase {
class ECString;
template <class T> struct ECHashParams {};
template <class K, class V, class P> struct ECHashMap { int d[4]; };
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
struct NamedMemberLookup {};
struct IAttribute;

template<class T> struct AttrSize { enum { words = 10 }; };
template<> struct AttrSize<unsigned int> { enum { words = 4 }; };

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[AttrSize<T>::words];
};

template <>
class Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBaseA;

class AttrBaseB {
public:
    virtual ~AttrBaseB();
};

class SmartObject : public Messages::MessageObserver, public AttrBaseA, public AttrBaseB {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* attribute);
    virtual ~GUIScene();
    char pad[0xc0 - 0x24];
};

class GUICredits : public GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUICredits();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrString;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrUInt;
    std::wstring credits;
};
}

// FUNCTION: 0x0071F6C0
GUI::GUICredits::~GUICredits()
{
}
