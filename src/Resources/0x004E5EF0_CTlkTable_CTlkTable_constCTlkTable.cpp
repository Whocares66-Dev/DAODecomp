namespace std {
template <class T>
struct vector {
    vector(unsigned int count);
    vector(const vector& other);
    ~vector();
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
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int unk4[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    MessageObserver();
    MessageObserver(const MessageObserver& other);
    virtual void OnNotify(void* message);
};
}

class CTlkTable : public Messages::MessageObserver {
public:
    struct TlkEntry;
    CTlkTable();
    CTlkTable(const CTlkTable& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CTlkTable();

    char unk1C;
    int unk20;
    std::vector<TlkEntry> entries;
};

// FUNCTION: 0x004E5EF0
CTlkTable::CTlkTable(const CTlkTable& other) : Messages::MessageObserver(other), unk1C(other.unk1C), unk20(other.unk20), entries(other.entries)
{
}
