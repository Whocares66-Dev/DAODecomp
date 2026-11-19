// Candidate for 0x004E6060 CTlkTable::CTlkTable. Check: python tools/daocheck.py <this file>

namespace std {
template <class T>
struct vector {
    vector(unsigned int count);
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
    virtual void OnNotify(void* message);
};
}

class CTlkTable : public Messages::MessageObserver {
public:
    struct TlkEntry;
    CTlkTable();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CTlkTable();

    char unk1C;
    int unk20;
    std::vector<TlkEntry> entries;
};

// FUNCTION: 0x004E6060
CTlkTable::CTlkTable() : unk1C(0), unk20(0), entries(0)
{
    RegisterMessageHandlers();
}
