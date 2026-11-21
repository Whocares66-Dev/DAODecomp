// Constructs conversation attributes, registers their names, and binds the object token.
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int allocator;
    union { wchar_t* ptr; int buf[4]; } storage;
    unsigned int size;
    unsigned int capacity;
};
template<class T> class vector;
template<> class vector<void*> {
public:
    vector(unsigned int n) throw();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver();
    int observers;
};
class MessageReceiver {
public:
    virtual int GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual void* Clone();
};
}

namespace ECBase { class ECString {}; template<class T> class ECDynArray {}; template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
class Response;
namespace SmartData {
class NoMemberLookup {}; class IndexedPointerMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class O> class Attribute;
class IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(std::wstring* name, unsigned int key);
};
class NamedMemberLookup {};
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::wstring& value);
    ~Attribute();
    int pad[10];
};
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const bool& value) throw();
    ~Attribute() throw();
    int pad[4];
};
template<> class Attribute<ECBase::ECDynArray<Response*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::vector<void*>& value);
    ~Attribute() throw();
    int pad[7];
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(std::wstring* name, unsigned int key);
    int pad[12];
};
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public:
    SmartObject();
};
typedef Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> StringAttribute;
typedef Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> BoolAttribute;
typedef Attribute<ECBase::ECDynArray<Response*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> ResponsesAttribute;
class TokenObject {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual unsigned char SetMemberName(std::wstring* name, unsigned int key);
};
class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, SmartObject* object);
    int pad0;
    TokenObject inner4;
};
}

unsigned int Crc32Wide(void* data, int length);

class GameModeDialog;

class ConversationData : public SmartData::SmartObject {
public:
    ConversationData(GameModeDialog* ownerDialog);
    virtual int GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ConversationData();
    SmartData::StringAttribute npcLine;
    SmartData::StringAttribute picture;
    SmartData::ResponsesAttribute responses;
    SmartData::BoolAttribute responsesReady;
    SmartData::BoolAttribute hasVO;
    GameModeDialog* owner;
};

// FUNCTION: 0x0068FF10
ConversationData::ConversationData(GameModeDialog* ownerDialog)
    : SmartObject(),
      npcLine(std::wstring()),
      picture(std::wstring()),
      responses(std::vector<void*>(0)),
      responsesReady(false),
      hasVO(false)
{
    owner = ownerDialog;
    {
        std::wstring name(L"NPCLine");
        wchar_t* data = name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage;
        unsigned int key = Crc32Wide(data, name.size);
        ((SmartData::IAttribute*)this)->AddMember(key, &npcLine);
        ((SmartData::IAttribute*)this)->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Responses");
        wchar_t* data = name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage;
        unsigned int key = Crc32Wide(data, name.size);
        ((SmartData::IAttribute*)this)->AddMember(key, &responses);
        ((SmartData::IAttribute*)this)->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"ResponsesReady");
        wchar_t* data = name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage;
        unsigned int key = Crc32Wide(data, name.size);
        ((SmartData::IAttribute*)this)->AddMember(key, &responsesReady);
        ((SmartData::IAttribute*)this)->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Picture");
        wchar_t* data = name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage;
        unsigned int key = Crc32Wide(data, name.size);
        ((SmartData::IAttribute*)this)->AddMember(key, &picture);
        ((SmartData::IAttribute*)this)->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"HasVO");
        wchar_t* data = name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage;
        unsigned int key = Crc32Wide(data, name.size);
        ((SmartData::IAttribute*)this)->AddMember(key, &hasVO);
        ((SmartData::IAttribute*)this)->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Conversation");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        wchar_t* data = name.capacity >= 8 ? name.storage.ptr : (wchar_t*)&name.storage;
        unsigned int key = Crc32Wide(data, name.size);
        tm->SetObject(key, this);
        tm->inner4.SetMemberName(&name, key);
    }
}

