// These two slots use the base implementations defined in src/Data/IAttribute.cpp.
// Consume their header's pure specifiers in static constants to preserve the
// original virtual slots without adding instance data.
#include <hash_map>
#define HasMember(id) HasMember(id); static const int HasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int GetMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// The standalone headers carry distinct partial declarations of the message
// bases and their containers. Keep those declarations in their header scopes.
namespace ObserverHeader {
#include "Messages/Observer.h"
}
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#define Observer ObservableObserverView
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
#include <string>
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
    virtual void NotifyObservers() { IAttribute::NotifyObservers(); }
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag() { return IAttribute::GetTypeTag(); }
    virtual bool SetFromAttribute(void* other) { return IAttribute::SetFromAttribute(other); }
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
 int pad[(0xc0 - 0x28) / 4];
};
class GUILightLoading : public GUIScene {
public:
 GUILightLoading();
 virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUILightLoading();
};
}

// FUNCTION: 0x007280B0
GUI::GUILightLoading::GUILightLoading()
    : GUIScene(L"LightLoading", L"load_light", 8, 1, 0x10)
{
}
