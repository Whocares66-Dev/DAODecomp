#include <string>
#include <vector>
#include <hash_map>

namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

// These independently consolidated headers describe overlapping support classes.
// Isolate the alternate declarations while retaining each verified definition.
#define Messages ReceiverHeader
#include "Messages/MessageReceiver.h"
#undef Messages
#include "Messages/MessageObserver.h"
// These slots inherit the out-of-line defaults defined in IAttribute.cpp.
// Absorb the header's pure specifiers without adding object data or vtable slots.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#define SetFromAttribute(other) SetFromAttribute(other); static const int setFromAttributePureSpecifier
#include "SmartData/IAttribute.h"
#undef SetFromAttribute
#undef GetMemberId
#undef HasMember
#define Messages ObserverHeader
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute : public IAttribute, public Messages::Observable {
public: virtual void* FindMember(unsigned int token); virtual ~Attribute();
 virtual int* GetTypeTag();
 virtual double GetNumber();
 virtual void* GetText(void* out);
 virtual void* GetTextInto(void* outText);
 virtual void NotifyObservers();
 virtual void vf20();
 virtual void* CreateMemberIterator();
 virtual void SetFromText(void* text);
 virtual void* GetMemberName(unsigned int key);
 virtual unsigned char SetMemberName(void* name, unsigned int key);
 virtual void RemoveMember(unsigned int key);
 virtual void AddMember(unsigned int key, void* value);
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
class GUIConversation : public GUIScene {
public:
 GUIConversation();
 virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIConversation();
 virtual void OnShow();
};
}

// FUNCTION: 0x007336E0
GUI::GUIConversation::GUIConversation()
    : GUIScene(L"Conversation", L"conversation", 5, 0, 0)
{
}
