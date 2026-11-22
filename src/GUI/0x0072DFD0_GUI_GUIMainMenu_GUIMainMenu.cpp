#include "Messages/MessageReceiver.h"

// Isolate the alternate dependency views supplied by the standalone headers.
#define Observable ObserverObservable
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Observable

#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverBase
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver
// These slots inherit the concrete implementations in SmartData::IAttribute.
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include <string>

// Keep the original out-of-line string construction and destruction calls.
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute : public IAttribute, public Messages::Observable {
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
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject();
};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
 virtual void OnShow(); virtual void Close(); virtual void Hide();
 virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIScene(); virtual void OnNotify(void*);
 int pad[(0xc0 - sizeof(SmartData::SmartObject)) / 4];
};
class GUIMainMenu : public GUIScene {
public:
 GUIMainMenu();
 virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIMainMenu(); virtual void OnShow();
};
}

// FUNCTION: 0x0072DFD0
GUI::GUIMainMenu::GUIMainMenu()
    : GUIScene(L"MainMenu", L"MainMenu", 5, 0, 0x20)
{
}


