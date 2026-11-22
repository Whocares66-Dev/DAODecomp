class TlkString;
namespace ECBase { template<class K> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class __declspec(novtable) IAttribute { public:
 virtual void FindMember(); virtual ~IAttribute() {} virtual int HasMember(unsigned int);
 virtual void AddMember(unsigned int,void*); virtual void RemoveMember(); virtual unsigned char SetMemberName(void*, unsigned int);
};
class InternalStorage {};
class CustomStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const void* value) throw();
    ~Attribute();
    int pad[4];
};

template<> class Attribute<unsigned char,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const void*); ~Attribute(); int pad[4]; };
template<> class Attribute<TlkString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const TlkString*); ~Attribute(); int pad[4]; };
template<> class __declspec(novtable) Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute {
public:
 virtual void FindMember(); virtual ~Attribute() {}
 virtual void AddMember(unsigned int, void*); virtual void RemoveMember(); virtual unsigned char SetMemberName(void*, unsigned int);
};
class SmartObject {
public:
    SmartObject();
    ~SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    int pad[1];
};
}

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int allocator;
    void* ptr;
    int pad0[3];
    unsigned size;
    unsigned capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class __declspec(novtable) Observable { public: virtual ~Observable() {} int pad[13]; };
class __declspec(novtable) MessageObserver {
public:
    virtual void OnNotify();
    int pad[4];
};
}

class TlkString {};

namespace GUI {
template <class T>
class AppearanceSlider {};

template <>
class AppearanceSlider<float> : public SmartData::SmartObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>, public Messages::Observable {
public:
    AppearanceSlider(unsigned int group, const TlkString* name, float value, bool integral, float min, float max);
    virtual ~AppearanceSlider();
    SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
    int pad78[9];
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification> attr9c;
    int padac;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrb0;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrc0;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrd0;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attre0;
};
}


// FUNCTION: 0x00737460
GUI::AppearanceSlider<float>::AppearanceSlider(unsigned int group, const TlkString* name, float value, bool integral, float min, float max)
    : SmartData::SmartObject(), attr58(&group), attr68(name), attr9c(&value), attrb0(&min), attrc0(&max), attrd0(&(*reinterpret_cast<bool*>(&group) = true, *reinterpret_cast<bool*>(&group))), attre0(&integral)
{
    SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>* b = this;
    {
        std::wstring s(L"Group");
        void* p = s.capacity >= 8 ? s.ptr : &s.ptr;
        group = Crc32Wide(p, s.size);
        b->AddMember(group, &attr58);
        b->SetMemberName(&s, group);
    }
    {
        std::wstring s(L"Name");
        void* p = s.capacity >= 8 ? s.ptr : &s.ptr;
        unsigned int key = Crc32Wide(p, s.size);
        b->AddMember(key, &attr68);
        b->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Value");
        void* p = s.capacity >= 8 ? s.ptr : &s.ptr;
        unsigned int key = Crc32Wide(p, s.size);
        b->AddMember(key, &attr9c);
        b->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Min");
        void* p = s.capacity >= 8 ? s.ptr : &s.ptr;
        unsigned int key = Crc32Wide(p, s.size);
        b->AddMember(key, &attrb0);
        b->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Max");
        void* p = s.capacity >= 8 ? s.ptr : &s.ptr;
        unsigned int key = Crc32Wide(p, s.size);
        b->AddMember(key, &attrc0);
        b->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Enabled");
        void* p = s.capacity >= 8 ? s.ptr : &s.ptr;
        unsigned int key = Crc32Wide(p, s.size);
        b->AddMember(key, &attrd0);
        b->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Integral");
        void* p = s.capacity >= 8 ? s.ptr : &s.ptr;
        unsigned int key = Crc32Wide(p, s.size);
        b->AddMember(key, &attre0);
        b->SetMemberName(&s, key);
    }
}
