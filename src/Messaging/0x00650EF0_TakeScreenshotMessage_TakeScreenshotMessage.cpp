namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
}

namespace Messages { class GameMessage : public Message { public: GameMessage(); }; }
class __declspec(novtable) TakeScreenshotMessage : public Messages::GameMessage {
public:
    bool flag4;
    std::wstring name8;
    std::wstring name24;
    std::wstring name40;
    std::wstring name5c;
    virtual ~TakeScreenshotMessage();
};

// FUNCTION: 0x00650EF0
TakeScreenshotMessage::~TakeScreenshotMessage()
{
}
