#define wstring NativeWString
#include <string>
// Recovered headers contain independent declarations of common dependencies.
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"
#undef Messages
#include "Messages/MessageObserver.h"
// These slots have concrete base implementations in this build.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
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
#undef wstring
#include "StdWString.h"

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
 int pad[(0xc0 - 0x24) / 4];
};
class GUICutscene : public GUIScene {
public:
 GUICutscene();
 virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUICutscene();
};
}

// FUNCTION: 0x007334C0
GUI::GUICutscene::GUICutscene()
    : GUIScene(L"Cutscene", L"Cutscene", 5, 0, 0)
{
}
