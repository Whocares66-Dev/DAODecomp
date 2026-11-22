#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

// MessageObserver.h supplies the base declarations used below.
// The standalone headers describe those bases independently.
namespace StandaloneMessageHeaders {
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}
namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void FindMember();
};

}

template<int N> class SubobjectAt {
public:
    virtual void FindMember();
    int pad[(N - 4) / 4];
};

namespace GUI {

class GUIScene : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SubobjectAt<0xA0> {
public:
    GUIScene(const GUIScene& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIScene();
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* attribute);
};

class GUICharGenBase : public GUI::GUIScene {
public:
    __forceinline GUICharGenBase(const GUICharGenBase& other) : GUIScene(other), field0xC0(other.field0xC0) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
    int field0xC0;
};

}

// FUNCTION: 0x00733FF0
void* GUI::GUICharGenBase::Clone()
{
    return new GUICharGenBase(*this);
}



