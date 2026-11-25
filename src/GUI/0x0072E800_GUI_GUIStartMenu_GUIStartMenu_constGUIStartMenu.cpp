#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#define DAO_ADOPT_STORE_TYPES
#include "SmartData/IAttribute.h"
#undef DAO_ADOPT_STORE_TYPES
#include "Messages/MessageObserver.h"

#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public: Attribute(const Attribute&); ~Attribute();
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();

};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual ~SmartObject(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 GUIScene(const GUIScene&); virtual void OnShow(); virtual void Close(); virtual void Hide();
 virtual void OnNotify(void*); virtual ~GUIScene(); int pad[(0xC0 - 0x28) / 4];
};
class GUIStartMenu : public GUIScene {
public:
 GUIStartMenu(const GUIStartMenu&); virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone();
 virtual int RegisterClass(); virtual ~GUIStartMenu(); virtual void Close();
 SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data;
};
}
// FUNCTION: 0x0072E800
GUI::GUIStartMenu::GUIStartMenu(const GUIStartMenu& other) : GUIScene(other), data(other.data) {}
