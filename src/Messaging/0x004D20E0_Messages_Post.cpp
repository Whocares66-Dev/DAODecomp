namespace Messages {

struct MessageResource {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(int flags);
};

struct PostedMessage {
    void* receiver;
    MessageResource* message;
    PostedMessage(void* r, void* m) : receiver(r), message((MessageResource*)m) {}
    ~PostedMessage() { if (message) message->Slot4(1); }
};

}

namespace std {
template<class T> struct deque {
    void push_back(const T& v);
};
}

namespace Messages {
class MessageRegistry {
public:
    static std::deque<PostedMessage>* Get();
};

void Post(void* message, void* receiver);
}

// FUNCTION: 0x004D20E0
void Messages::Post(void* message, void* receiver)
{
    PostedMessage m(receiver, message);
    MessageRegistry::Get()->push_back(m);
}
