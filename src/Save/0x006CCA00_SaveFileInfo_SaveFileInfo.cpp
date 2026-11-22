unsigned int Crc32Wide(void*, int);
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    const wchar_t* data() const { const wchar_t* p = storage.ptr; if (capacity < 8) p = (const wchar_t*)&storage; return p; }
    __forceinline const wchar_t* c_str() const { return capacity >= 8 ? storage.ptr : (const wchar_t*)&storage; }
    unsigned int size() const { return len; }
    int pad;
    union { int buf[4]; wchar_t* ptr; } storage;
    unsigned int len, capacity;
};
}
namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void*);
    virtual void OnNotifierDestroyed(void*);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void*);
};
class Observable {
public:
    virtual ~Observable();
    int observers;
};
}
namespace ECBase {
struct ECString { int pad[7]; };
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap { int pad[4]; };
}
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember();
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const T&) throw();
    Attribute(const std::wstring&);
    ~Attribute();
    int pad[sizeof(T) == 4 ? 4 : 10];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember();
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    int pad[11];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    SmartObject();
    virtual ~SmartObject();
};
}
class SaveFileInfo : public SmartData::SmartObject {
public:
    SaveFileInfo(int slot, int saveType, unsigned int keyLow, unsigned int keyHigh, const ECBase::ECString& name);
    virtual ~SaveFileInfo();
    int unk54;
    unsigned int keyLow, keyHigh;
    SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a60, a70;
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a80;
    SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> aA8;
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> aB8, aE0, a108, a130, a158;
};
// FUNCTION: 0x006CCA00
SaveFileInfo::SaveFileInfo(int slot, int saveType, unsigned int low, unsigned int high, const ECBase::ECString& name)
    : keyLow(low), keyHigh(high), a60(slot), a70((slot = saveType, slot)), a80(std::wstring()), aA8((slot = 0, slot)), aB8(std::wstring()), aE0(std::wstring()), a108(name), a130(std::wstring()), a158(std::wstring())
{
    { std::wstring s(L"Slot"); slot = Crc32Wide((void*)s.data(), s.size()); ((SmartData::IAttribute*)this)->AddMember(slot, &a60); ((SmartData::IAttribute*)this)->SetMemberName(&s, slot); }
    { std::wstring s(L"SaveType"); unsigned int k = Crc32Wide((void*)s.data(), s.size()); ((SmartData::IAttribute*)this)->AddMember(k, &a70); ((SmartData::IAttribute*)this)->SetMemberName(&s, k); }
    { std::wstring s(L"Name"); unsigned int k = Crc32Wide((void*)s.c_str(), s.size()); ((SmartData::IAttribute*)this)->AddMember(k, &a80); ((SmartData::IAttribute*)this)->SetMemberName(&s, k); }
    { std::wstring s(L"ClassID"); unsigned int k = Crc32Wide((void*)s.c_str(), s.size()); ((SmartData::IAttribute*)this)->AddMember(k, &aA8); ((SmartData::IAttribute*)this)->SetMemberName(&s, k); }
    { std::wstring s(L"Area"); unsigned int k = Crc32Wide((void*)s.c_str(), s.size()); ((SmartData::IAttribute*)this)->AddMember(k, &aB8); ((SmartData::IAttribute*)this)->SetMemberName(&s, k); }
    { std::wstring s(L"Story"); unsigned int k = Crc32Wide((void*)s.c_str(), s.size()); ((SmartData::IAttribute*)this)->AddMember(k, &aE0); ((SmartData::IAttribute*)this)->SetMemberName(&s, k); }
    { std::wstring s(L"Screenshot"); unsigned int k = Crc32Wide((void*)s.c_str(), s.size()); ((SmartData::IAttribute*)this)->AddMember(k, &a108); ((SmartData::IAttribute*)this)->SetMemberName(&s, k); }
    { std::wstring s(L"TimePlayed"); unsigned int k = Crc32Wide((void*)s.c_str(), s.size()); ((SmartData::IAttribute*)this)->AddMember(k, &a130); ((SmartData::IAttribute*)this)->SetMemberName(&s, k); }
    { std::wstring s(L"LastPlayed"); unsigned int k = Crc32Wide((void*)s.c_str(), s.size()); ((SmartData::IAttribute*)this)->AddMember(k, &a158); ((SmartData::IAttribute*)this)->SetMemberName(&s, k); }
}
