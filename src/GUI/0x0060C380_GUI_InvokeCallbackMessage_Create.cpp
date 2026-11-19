namespace std {
class wstring {
public:
    ~wstring();
    int buf[5];
};
}

namespace Messages {
class Message {
public:
    ~Message();
    int unk00;
};
class GameMessage : public Message {
public:
};
}

namespace GUI {
class InvokeCallbackMessage : public Messages::GameMessage {
public:
    InvokeCallbackMessage();
    ~InvokeCallbackMessage();
    static void* Create();
    std::wstring name4;
    int pad18[2];
    std::wstring name20;
    int pad34[2];
    std::wstring name3C;
    int pad50[2];
};
}

// FUNCTION: 0x0060C380
void* GUI::InvokeCallbackMessage::Create()
{
    InvokeCallbackMessage* p = new InvokeCallbackMessage();
    return p;
}
