#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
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
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass

// VC8 treats a local real string as a /GS buffer and adds a second cookie.
// Keep its original EH-only frame with int-aligned storage, while constructing
// and destroying a real ECString and using only its public string interface.
class LocalECString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    LocalECString(const LocalECString&);
    LocalECString& operator=(const LocalECString&);
public:
    LocalECString(const wchar_t* text) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
    }
    ~LocalECString() { get().~ECString(); }
    ECBase::ECString& get() { return *(ECBase::ECString*)storage; }
    const ECBase::ECString& get() const { return *(const ECBase::ECString*)storage; }
    operator const ECBase::ECString&() const { return get(); }
    const wchar_t* c_str() const { return get().c_str(); }
    unsigned size() const { return get().size(); }
};

class LocString {
public:
    LocString();
    unsigned char resolved;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    unsigned int stringId;
    LocalECString text;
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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
};

class GUIDeath : public GUIScene {
public:
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIDeath_data;
    GUIDeath();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUIDeath();
    virtual void Close();
};
}

// FUNCTION: 0x0072E4F0
GUI::GUIDeath::GUIDeath()
    : GUIScene(LocalECString(L"DeathScreen"), LocalECString(L"DeathScreen"), 5, 0, 0),
      GUIDeath_data(LocString())
{
    { LocalECString hint(L"GUIDeath");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int key = Crc32Wide((void*)hint.c_str(), hint.size());
    tm->SetObject(key, this);
    tm->sub.SetMemberName(&hint.get(), key);
    }
    { LocalECString hint2(L"DeathHint");
    unsigned int key2 = Crc32Wide((void*)hint2.c_str(), hint2.size());
    ((DeathMemberMap*)this)->AddMember(key2, &GUIDeath_data);
    ((DeathMemberMap*)this)->SetMemberName(&hint2.get(), key2); }
}
