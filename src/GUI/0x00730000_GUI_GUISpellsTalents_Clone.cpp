// Some headers carry partial declarations of their dependencies. Give those
// declarations distinct names here while including each class's own header.
#include "Messages/MessageReceiver.h"

#include "Messages/Observer.h"

#include "Messages/Observable.h"

#include "Messages/MessageObserver.h"
namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class U, class V, class W> class Attribute {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};

class AttrPair : public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual ~AttrPair();
};

class SmartObject : public Messages::MessageObserver, public AttrPair {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(void* parent);
    virtual void* OnShow();
    virtual void* Close();
    virtual void* Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
};
}

namespace GUI {
class GUISpellsTalents : public GUI::GUIScene {
public:
    GUISpellsTalents(void* parent) : GUI::GUIScene(parent) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~GUISpellsTalents();
    virtual void* OnShow();
    virtual void* Close();
    int pad0[(0xc0 - sizeof(GUIScene)) / 4];
};
}

// FUNCTION: 0x00730000
void* GUI::GUISpellsTalents::Clone()
{
    return new GUISpellsTalents(this);
}
