#include <windows.h>
#include <xstring>
// This constructor calls the wide-string operations out of line.
#define __forceinline __declspec(noinline) inline

#pragma push_macro("throw")
// Match the out-of-line wide-string destructor used by this constructor.
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"

#undef __forceinline
#undef GetClassInfo
#undef RegisterClass

// Named attributes inherit the two out-of-line definitions in Data/IAttribute.cpp.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef HasMember
#undef GetMemberId
#include "Messages/MessageObserver.h"

// The standalone headers also declare reduced views of neighboring classes.
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver

#define vector ObservableVector
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef vector

#define vector ObserverVector
#define Observable ObservedObservable
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef Observable
#undef vector
namespace ECBase {
template <class K, class V, class P> class ECHashMap {};
template <class T> class ECHashParams {};
}

namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    Attribute(void* value);
    Attribute(const std::wstring& value);
    __declspec(nothrow) Attribute(const float& value);
    __declspec(nothrow) Attribute(const bool& value);
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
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

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScreenshotInfo : public SmartData::SmartObject {
public:
    int pad0[(0x58 - sizeof(SmartData::SmartObject))/4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58; int p58[7];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a80; int p80[7];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> aa8; int pa8[7];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ad0; int pd0[7];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> af8; int pf8[7];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a120; int p120[7];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a148; int p148[7];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a170; int p170[7];
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a198; int p198[1];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1a8; int p1a8[1];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1b8; int p1b8[1];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1c8; int p1c8[1];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1d8;
    GUIScreenshotInfo();
    void Init(const std::wstring* a, const std::wstring* b, const std::wstring* c, const std::wstring* d, const std::wstring* e, const std::wstring* f, const std::wstring* g, const std::wstring* h, bool b1, bool b2, bool b3, bool b4);
    // Keep the initialization scope inline so string storage can be reused.
#pragma inline_depth(0)
    __forceinline void InitEmpty() {
    std::wstring s1f = std::wstring(L"");
    std::wstring s20 = std::wstring(L"");
    std::wstring s21 = std::wstring(L"");
    std::wstring s22 = std::wstring(L"");
    std::wstring s23 = std::wstring(L"");
    std::wstring s24 = std::wstring(L"");
    std::wstring s1d = std::wstring(L"");
    std::wstring s1e = std::wstring(L"");
    Init(&s1e, &s1d, &s24, &s23, &s22, &s21, &s20, &s1f, false, false, true, false);
}

    virtual ~GUIScreenshotInfo();
};
}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> StrAttr;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> FloatAttr;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttr;

#pragma inline_depth(0)
// FUNCTION: 0x00623BC0
GUI::GUIScreenshotInfo::GUIScreenshotInfo()
    : a58(std::wstring()), a80(std::wstring()), aa8(std::wstring()), ad0(std::wstring()),
      af8(std::wstring()), a120(std::wstring()), a148(std::wstring()), a170(std::wstring()),
      a198(0.0f), a1a8(false), a1b8(false), a1c8(false), a1d8(false)
{ InitEmpty(); }

