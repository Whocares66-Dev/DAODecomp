class Message {
public:
    virtual void* GetKey();
    bool flag;
};

class MessageHandler {
public:
    virtual void Slot0();
    virtual bool Handle(Message* a, Message* b);
};

class MessageRegistry {
public:
    char pad0[0x10];
    MessageHandler* Find(void* a, void* b);
    bool Dispatch(Message* a, Message* b);
};

// FUNCTION: 0x004D8330
bool MessageRegistry::Dispatch(Message* a, Message* b)
{
    void* ka = a->GetKey();
    void* kb = b->GetKey();
    if (a->flag) {
        MessageHandler* h = Find(ka, kb);
        if (h != 0)
            return h->Handle(a, b);
    }
    return false;
}
