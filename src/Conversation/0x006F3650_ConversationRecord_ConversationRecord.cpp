// Candidate for 0x006F3650 ConversationRecord::~ConversationRecord.

namespace ECBase {
template <class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
}

struct unk_ptr {};
class Stub {
public:
    void* GetAddress_0xC();
};
class ConversationLine;

namespace SmartData {
class AttrA {
public:
    virtual ~AttrA();
};
class AttrB {
public:
    virtual ~AttrB();
    int pad;
};
template <class T, class L, class S, class N> class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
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
                    public Attribute<int, int, int, int> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class ConversationRecord : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECDynArray<ConversationLine*>, int, int, int> attr;
    virtual ~ConversationRecord();
};

// FUNCTION: 0x006F3650
ConversationRecord::~ConversationRecord() {
    char freeStorage = 0;
    reinterpret_cast<ECBase::ECDynArray<unk_ptr>*>(reinterpret_cast<Stub*>(&attr)->GetAddress_0xC())->DestroyAll(freeStorage);
}
