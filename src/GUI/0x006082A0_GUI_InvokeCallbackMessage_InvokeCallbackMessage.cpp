// Candidate for 0x006082A0 GUI::InvokeCallbackMessage::~InvokeCallbackMessage.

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
    ~InvokeCallbackMessage();
    std::wstring name4;
    int pad18[2];
    std::wstring name20;
    int pad34[2];
    std::wstring name3C;
};
}

// FUNCTION: 0x006082A0
GUI::InvokeCallbackMessage::~InvokeCallbackMessage()
{
}
