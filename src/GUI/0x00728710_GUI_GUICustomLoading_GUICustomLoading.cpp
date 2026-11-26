#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "SmartData/ObserverNotification.h"
namespace ECBase { class ECString; template<class K> class ECHashParams; template<class K, class V, class P> class ECHashMap; }

namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};

class IAttribute;

template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};
}

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual Messages::MessageReceiver* Clone();
    virtual int RegisterClass();
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~GUIScene();
};

class BaseAt20 {
public:
    virtual void Tock();
};

class GUICustomLoading : public GUIScene, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public BaseAt20 {
public:
    virtual ~GUICustomLoading();
    int pad24[39];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUICustomLoading_data;
};

// FUNCTION: 0x00728710
GUICustomLoading::~GUICustomLoading() {}
}
