#include <windows.h>
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass

// Named attributes inherit the two out-of-line definitions in Data/IAttribute.cpp.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef HasMember
#undef GetMemberId
#include "Messages/MessageObserver.h"

#include "Messages/MessageReceiver.h"

#include "Messages/Observable.h"

#include "Messages/Observer.h"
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
    Attribute(const ECBase::ECString& value);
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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

namespace {
// VC8 reuses the constructor's stack slots for these eight strings. Word-aligned
// storage keeps the original EH frame when their addresses are passed to Init.
class ScreenshotString {
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
public:
    explicit __forceinline ScreenshotString(const wchar_t* text) {
        get()->ECString::ECString(text);
    }
    __forceinline ~ScreenshotString() { get()->~ECString(); }
    __forceinline ECBase::ECString* get() {
        return reinterpret_cast<ECBase::ECString*>(storage);
    }

private:
    ScreenshotString(const ScreenshotString&);
    ScreenshotString& operator=(const ScreenshotString&);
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
    void Init(const ECBase::ECString* filename, const ECBase::ECString* title,
              const ECBase::ECString* description, const ECBase::ECString* date,
              const ECBase::ECString* hero, const ECBase::ECString* heroClassID,
              const ECBase::ECString* status, const ECBase::ECString* type,
              bool online, bool selected, bool display, bool infoChanged);
    // Keep the initialization scope inline so string storage can be reused.
#pragma inline_depth(0)
    __forceinline void InitEmpty() {
        ScreenshotString type(L"");
        ScreenshotString status(L"");
        ScreenshotString heroClassID(L"");
        ScreenshotString hero(L"");
        ScreenshotString date(L"");
        ScreenshotString description(L"");
        ScreenshotString title(L"");
        ScreenshotString filename(L"");
        Init(filename.get(), title.get(), description.get(), date.get(),
             hero.get(), heroClassID.get(), status.get(), type.get(), false, false, true, false);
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
    : a58(ECBase::ECString()), a80(ECBase::ECString()), aa8(ECBase::ECString()), ad0(ECBase::ECString()),
      af8(ECBase::ECString()), a120(ECBase::ECString()), a148(ECBase::ECString()), a170(ECBase::ECString()),
      a198(0.0f), a1a8(false), a1b8(false), a1c8(false), a1d8(false)
{ InitEmpty(); }
