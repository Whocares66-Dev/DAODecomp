// Candidate for 0x00474FD0 Messages::MessageFactoryEntry::~MessageFactoryEntry.

namespace std {
class wstring {
public:
    int storage[6];
    ~wstring();
};
}

struct MessageFactoryResource {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(int flags);
};

namespace Messages {
class MessageFactoryEntry {
public:
    int unk0;
    std::wstring name;
    int unk1C;
    MessageFactoryResource* unk20;
    ~MessageFactoryEntry();
};
}

// FUNCTION: 0x00474FD0
Messages::MessageFactoryEntry::~MessageFactoryEntry() {
    MessageFactoryResource* r = this->unk20;
    if (r) {
        r->Slot4(1);
    }
}
