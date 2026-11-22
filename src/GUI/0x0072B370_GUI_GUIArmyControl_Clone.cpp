// MessageObserver.h carries its own, incompatible MessageReceiver declaration.
// Keep the standalone receiver available without colliding with that declaration.
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver
#include "Messages/MessageObserver.h"
// These two slots use the out-of-line IAttribute defaults in this hierarchy.
// Retain their declarations and vtable positions, but make the defaults concrete.
#define HasMember(arg) HasMember(arg); static const int HasMemberIsAbstract
#define GetMemberId(arg) GetMemberId(arg); static const int GetMemberIdIsAbstract
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class AttrB {
public:
    virtual ~AttrB();
    int pad;
};

template<class Map, class Lookup, class Storage, class Notify>
class Attribute : public IAttribute, public AttrB {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    int pad[4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int>>, NamedMemberLookup, InternalStorage, ObserverNotification> {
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    GUIScene(const GUIScene& other);
    int pad[0x22];
};

class GUIArmyControl : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIArmyControl();
    virtual void OnShow();
};
}

// FUNCTION: 0x0072B370
void* GUI::GUIArmyControl::Clone()
{
    return new GUIArmyControl(*this);
}
