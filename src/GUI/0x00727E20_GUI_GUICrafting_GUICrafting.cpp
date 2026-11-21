namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    int raw0;
    int raw1;
    int raw2;
    int raw3;
    unsigned length;
    unsigned capacity;
};

template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECBase {
template<class K, class V, class P> struct ECHashMap {};
template<class K> struct ECHashParams {};
}
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
struct NamedMemberLookup {};
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const Attribute& other);
    Attribute(const T& value);
    Attribute(const std::vector<void*>& value);
    ~Attribute();
    char pad0[0x10];
};

template<class T, class S, class N>
class Attribute<T, NamedMemberLookup, S, N> : public IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};

class TokenObserverStub {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void Assign(const std::wstring& name, unsigned int key);
    int pad;
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
    int pad0;
    TokenObserverStub tokenData;
};
}

namespace GUI {
class MessageReceiverStub {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiverStub();
    int unk4;
};

class ObserverStub {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~ObserverStub();
    char pad4[0x10];
};

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrStub;

class BaseEStub {
public:
    virtual ~BaseEStub();
};

class GUIScene : public MessageReceiverStub, public ObserverStub, public AttrStub, public BaseEStub {
public:
    GUIScene(const GUIScene& other);
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int mask, unsigned int flags);
    virtual void OnNotify(void* message);
    virtual ~GUIScene();
    char pad0[0xc0 - 0x24];
};

class GUICrafting : public GUIScene {
public:
    GUICrafting();
    GUICrafting(const GUICrafting& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUICrafting();
    virtual void OnShow();
    virtual void Close();

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUICrafting_data;
    SmartData::Attribute<void*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0xD0;
};

}

class CountIngredientsMessage;
class CraftItemMessage;

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

unsigned int Crc32Wide(void* data, int length);

// FUNCTION: 0x00727E20
GUI::GUICrafting::GUICrafting()
    : GUIScene(L"Crafting", L"Crafting", 3, 8, 0),
      GUICrafting_data(0u),
      field_0xD0(std::vector<void*>(0))
{
    unsigned int key;
    {
        std::wstring name(L"GUICrafting");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        key = Crc32Wide(name.capacity >= 8 ? (void*)name.raw0 : (void*)&name.raw0, name.length);
        tm->SetObject(key, this);
        tm->tokenData.Assign(name, key);
    }
    {
        std::wstring skill(L"Skill");
        key = Crc32Wide(skill.capacity >= 8 ? (void*)skill.raw0 : (void*)&skill.raw0, skill.length);
        ((AttrStub*)this)->AddMember(key, &GUICrafting_data);
        ((AttrStub*)this)->SetMemberName(&skill, key);
    }
    {
        std::wstring recipes(L"Recipes");
        key = Crc32Wide(recipes.capacity >= 8 ? (void*)recipes.raw0 : (void*)&recipes.raw0, recipes.length);
        ((AttrStub*)this)->AddMember(key, &field_0xD0);
        ((AttrStub*)this)->SetMemberName(&recipes, key);
    }
    {
        std::wstring cnt(L"CountIngredientsMessage");
        MessageFactoryRegistry::Get()->RegisterText<CountIngredientsMessage>(cnt);
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<CraftItemMessage>(L"CraftItemMessage");
    }
}




