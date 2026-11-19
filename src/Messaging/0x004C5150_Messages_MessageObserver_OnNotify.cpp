namespace Messages {

class MessageObserver {
public:
    void OnNotify(void* message);
};

void Send(void* a, void* b);

}

// FUNCTION: 0x004C5150
void Messages::MessageObserver::OnNotify(void* message)
{
    Send(message, (char*)this - 8);
}
