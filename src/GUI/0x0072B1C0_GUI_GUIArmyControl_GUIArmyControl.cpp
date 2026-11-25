#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// Isolate Observer's legacy vector declaration from the standard library.
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include <string>
namespace std {
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class Map, class Lookup, class Storage, class Notify> class Attribute {
public:
    virtual void* FindMember();
    virtual ~Attribute() {}
};

class AttrBase2 {
public:
    virtual ~AttrBase2() {}
};
}

namespace GUI {

class GUIScene : public Messages::MessageReceiver, public Messages::Observer,
                 public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartData::AttrBase2 {
public:
    GUIScene(const ECBase::ECString& name, const ECBase::ECString& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void OnNotify(void* message);
    virtual void Close();
    virtual void Hide();
    virtual ~GUIScene();
    int pad[0x26];
};

class GUIArmyControl : public GUIScene {
public:
    GUIArmyControl();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageReceiver* Clone();
    virtual int RegisterClass();
    virtual ~GUIArmyControl();
    virtual void OnShow();
};

}

// FUNCTION: 0x0072B1C0
GUI::GUIArmyControl::GUIArmyControl()
    : GUIScene(L"ArmyControl", L"ArmyControl", 1, 0, 0x0)
{
}
