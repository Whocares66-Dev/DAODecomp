namespace ECBase {
template<class K> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
template<class T> class ECDynArray {
public:
    void Clear(int freeMemory);
};
}

namespace std {
template<class T> class vector {
public:
    int unk00[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int unk00;
    void* storage[4];
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember(unsigned int);
};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T> class IndexedPointerMemberLookup {};
class AttrB { public: virtual ~AttrB(); char pad[0x38 - 4]; };
template<class A, class B, class C, class D> class Attribute {
public:
    Attribute(const std::vector<void*>& array);
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    ECBase::ECDynArray<unsigned int>* GetAddress_0xC();
    ~Attribute();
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
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrB {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace SmartData {
class TokenManager {
public:
    int unk0;
    Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> unk4;
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
};
}

class MapNoteList : public SmartData::SmartObject {
public:
    MapNoteList();
    virtual ~MapNoteList();
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, int, int, int> mapNotes;
    char padTail[0x74 - 0x5c];
    static MapNoteList* s_instance;
    static void* GetMapNotes();
};

// FUNCTION: 0x007C3F90
MapNoteList::MapNoteList() : mapNotes(std::vector<void*>(0))
{
    {
        std::wstring name(L"MapNotes");
        void* data; if (name.capacity >= 8) data = name.storage[0]; else data = &name.storage[0];
        unsigned int key = Crc32Wide(data, name.size);
        SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = this;
        a->AddMember(key, &mapNotes);
        a->SetMemberName(&name, key);
    }
    {
        unsigned int key2;
        std::wstring name2(L"MapNoteList");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        key2 = Crc32Wide(name2.capacity >= 8 ? name2.storage[0] : &name2.storage[0], name2.size);
        tm->SetObject(key2, this);
        tm->unk4.SetMemberName(&name2, key2);
    }
}
