namespace ECBase {
template <class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
template <class K, class V, class P> class ECHashMap {
public:
    int pad;
};
template <class K> class ECHashParams {
public:
    int pad;
};
}

class ConversationLine;

namespace std {
template <class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    wchar_t* ptr;
    int unk8[3];
    unsigned int size;
    unsigned int capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class NamedMemberLookup {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember(unsigned int key);
};
class AttrB {
public:
    virtual ~AttrB();
    int pad;
};
template <class T, class L, class S, class N> class Attribute : public IAttribute, public AttrB {
public:
    Attribute(const std::vector<void*>& value);
    virtual void FindMember();
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    int pad0[12];
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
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

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class ConversationRecord : public SmartData::SmartObject {
public:
    ConversationRecord();
    SmartData::Attribute<ECBase::ECDynArray<ConversationLine*>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    virtual ~ConversationRecord();
};

// FUNCTION: 0x006F3530
ConversationRecord::ConversationRecord() : attr(std::vector<void*>(0)) {
    std::wstring name(L"ConversationLines");
    unsigned int key = Crc32Wide(name.capacity >= 8 ? name.ptr : (wchar_t*)&name.ptr, name.size);
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >,
                         SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* self = this;
    self->AddMember(key, &attr);
    self->SetMemberName(&name, key);
}
