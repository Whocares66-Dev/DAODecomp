// Candidate for 0x006CBC20 GUI::GUITooltips::~GUITooltips

#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <xstring>
// Keep the original out-of-line string lifetime calls.
#pragma push_macro("throw")
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#undef __forceinline
#undef RegisterClass
#undef GetClassInfo
#include "Messages/MessageObserver.h"
// These default slots have implementations on IAttribute in the executable.
#define INHERITED_SLOT(method, args) method args; static const int method##PureSpecifier
#define HasMember(id) INHERITED_SLOT(HasMember, (id))
#define GetMemberId(name) INHERITED_SLOT(GetMemberId, (name))
#define GetTypeTag() INHERITED_SLOT(GetTypeTag, ())
#define SetFromAttribute(other) INHERITED_SLOT(SetFromAttribute, (other))
#define NotifyObservers() INHERITED_SLOT(NotifyObservers, ())
#include "SmartData/IAttribute.h"
#undef NotifyObservers
#undef SetFromAttribute
#undef GetTypeTag
#undef GetMemberId
#undef HasMember
#undef INHERITED_SLOT
// The standalone headers describe different views of the shared message bases.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
namespace StandaloneObserver {
#include "Messages/Observer.h"
}
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
class TlkString { public: int u; };
unsigned int Crc32Wide(void*, int);

namespace SmartData {
class NoMemberLookup { public: int unused; };
class NamedMemberLookup { public: int unused; };
class InternalStorage { public: int unused; };
class ObserverNotification { public: int unused; };

template<class T, class L, class S, class N>
class Attribute {
public:
    __declspec(noalias) Attribute(const T&) throw();
    ~Attribute();
    int pad[4];
};

template<class L, class S, class N>
class Attribute<TlkString, L, S, N> {
public:
    ~Attribute();
    int pad[13];
};

template<class L, class S, class N>
class Attribute<ECBase::ECString, L, S, N> {
public:
    Attribute(const std::wstring&);
    ~Attribute();
    int pad[10];
};
}

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual void* CreateMemberIterator();
};
}
namespace SmartData {
class SmartObject;
class TokenManager {
public: int unk0; Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> unk4;
public: static TokenManager* Get(); void SetObject(unsigned int, SmartObject*);
};
typedef Messages::Observable AttrBaseB;
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBaseB {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad[0xc0 - 0x28];
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring&, const std::wstring&, int, unsigned, unsigned);
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
};
class GUITooltips : public GUIScene {
public:
    GUITooltips();
    virtual ~GUITooltips();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unkC0, unkE8, unk110;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk138, unk148, unk158;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk168, unk178, unk188, unk198, unk1A8, unk1B8;
};
}
__forceinline unsigned NameHash(const std::wstring& name) {
 const wchar_t* data = name.heap; if (name._Myres < 8) data = name.buffer;
 return Crc32Wide((void*)data, name._Mysize);
}
__forceinline void RegisterObject(SmartData::SmartObject* object, const std::wstring& name) {
 SmartData::TokenManager* manager = SmartData::TokenManager::Get();
 unsigned hash = NameHash(name);
 manager->SetObject(hash, object);
 manager->unk4.SetMemberName((void*)&name, hash);
}
__forceinline void RegisterMember(SmartData::IAttribute* attributes, void* member, const std::wstring& name) {
 unsigned hash = NameHash(name);
 attributes->AddMember(hash, member);
 attributes->SetMemberName((void*)&name, hash);
}
// FUNCTION: 0x00725410
GUI::GUITooltips::GUITooltips() : GUIScene(L"Tooltips", L"Tooltips", 8, 0, 0),
 unkC0(std::wstring()), unkE8(std::wstring()), unk110(std::wstring()),
 unk138(0), unk148(0), unk158(0), unk168(0.0f), unk178(0.0f), unk188(0.0f), unk198(0.0f), unk1A8(0.0f), unk1B8(0.0f) {
 RegisterObject(this, L"GUITooltips");
 RegisterMember(this, &unkC0, L"TooltipText");
 RegisterMember(this, &unkE8, L"TooltipCompare0");
 RegisterMember(this, &unk110, L"TooltipCompare1");
 RegisterMember(this, &unk138, L"TooltipType");
 RegisterMember(this, &unk148, L"HostAnchor");
 RegisterMember(this, &unk158, L"TooltipAnchor");
 RegisterMember(this, &unk168, L"MinTooltipWidth");
 RegisterMember(this, &unk178, L"MaxTooltipWidth");
 RegisterMember(this, &unk188, L"HostX");
 RegisterMember(this, &unk198, L"HostY");
 RegisterMember(this, &unk1A8, L"HostWidth");
 RegisterMember(this, &unk1B8, L"HostHeight");
}
