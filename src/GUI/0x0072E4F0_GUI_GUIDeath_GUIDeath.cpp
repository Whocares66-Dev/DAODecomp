#include "Messages/Observer.h"
namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    int buf[4];
    int size;
    int cap;
    wchar_t* CStr() {
        wchar_t* p = *(wchar_t**)buf;
        if ((unsigned)cap < 8) p = (wchar_t*)buf;
        return p;
    }
};
}

namespace ECBase { class ECString : public std::wstring { public: ECString(const wchar_t* s) : std::wstring(s) {} }; }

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

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad4;
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
class TlkString;
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class IAttribute {
public:
    virtual void* FindMember(unsigned key) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned key);
    virtual void AddMember(unsigned key,void* value) = 0;
    virtual void RemoveMember(unsigned key) = 0;
    virtual unsigned char SetMemberName(void* name,unsigned key) = 0;
};
template<class T,class L,class S,class N> class Attribute {
public:
    Attribute(const LocString& s);
    ~Attribute();
    int pad[0x34/4];
};
template<> class Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned key);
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
    virtual void* GetClassInfo();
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
};

class GUIDeath : public GUIScene {
public:
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIDeath_data;
    GUIDeath();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIDeath();
    virtual void Close();
};
}

// FUNCTION: 0x0072E4F0
GUI::GUIDeath::GUIDeath()
    : GUIScene(ECBase::ECString(L"DeathScreen"), ECBase::ECString(L"DeathScreen"), 5, 0, 0),
      GUIDeath_data(LocString())
{
    { std::wstring hint(L"GUIDeath");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int key = Crc32Wide(hint.CStr(), hint.size);
    tm->SetObject(key, this);
    tm->sub.SetMemberName(&hint, key);
    }
    { std::wstring hint2(L"DeathHint");
    unsigned int key2 = Crc32Wide(hint2.CStr(), hint2.size);
    ((DeathMemberMap*)this)->AddMember(key2, &GUIDeath_data);
    ((DeathMemberMap*)this)->SetMemberName(&hint2, key2); }
}
