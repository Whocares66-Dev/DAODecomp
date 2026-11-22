#include "Messages/MessageReceiver.h"
// MessageObserver carries a separate receiver declaration with ClassInfo returns.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
// These two concrete defaults are inherited by the named member map.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int memberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include <windows.h>
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
// Preserve the external destructor and its caller unwind states.
#pragma push_macro("throw")
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#pragma auto_inline(off)
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"
#undef __forceinline
#pragma auto_inline(on)
#undef GetClassInfo
#undef RegisterClass

// The scene takes ECString references; these temporaries use its wide base layout.
class SceneString : public std::wstring {
public:
    SceneString(const wchar_t* text) : std::wstring(text) {}
};

__forceinline wchar_t* StringData(std::wstring& text) {
    wchar_t* p = text.heap;
    if (text._Myres < 8) p = text.buffer;
    return p;
}

class LocString {
public:
    LocString();
    unsigned char resolved;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

namespace ECBase { template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
class TlkString;
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T,class L,class S,class N> class Attribute {
public:
    Attribute(const LocString& s);
    ~Attribute();
    int pad[0x34/4];
};
template<> class Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned key);
    virtual void* GetMemberName(unsigned key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    virtual ~Attribute();
    virtual void AddMember(unsigned key,void* value);
    virtual void RemoveMember(unsigned key);
    virtual unsigned char SetMemberName(void* name,unsigned key);
};
class HashBase { public: virtual ~HashBase(); };
}
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned,SmartData::IAttribute*,ECBase::ECHashParams<unsigned> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> DeathMemberMap;
namespace SmartData {
class SmartObject;
class TokenManager {
public:
    int pad0;
    DeathMemberMap sub;
    void SetObject(unsigned int key, SmartObject* obj);
    static TokenManager* Get();
};

}
unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public DeathMemberMap, public HashBase {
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
    char pad0[0xc0 - 0x24];
    GUIScene(const ECBase::ECString& name, const ECBase::ECString& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
};

class GUIDeath : public GUIScene {
public:
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIDeath_data;
    GUIDeath();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIDeath();
    virtual void Close();
};
}

// FUNCTION: 0x0072E4F0
GUI::GUIDeath::GUIDeath()
    : GUIScene((const ECBase::ECString&)SceneString(L"DeathScreen"), (const ECBase::ECString&)SceneString(L"DeathScreen"), 5, 0, 0),
      GUIDeath_data(LocString())
{
    { std::wstring hint(L"GUIDeath");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int key = Crc32Wide(StringData(hint), hint._Mysize);
    tm->SetObject(key, this);
    tm->sub.SetMemberName(&hint, key);
    }
    { std::wstring hint2(L"DeathHint");
    unsigned int key2 = Crc32Wide(StringData(hint2), hint2._Mysize);
    ((DeathMemberMap*)this)->AddMember(key2, &GUIDeath_data);
    ((DeathMemberMap*)this)->SetMemberName(&hint2, key2); }
}
