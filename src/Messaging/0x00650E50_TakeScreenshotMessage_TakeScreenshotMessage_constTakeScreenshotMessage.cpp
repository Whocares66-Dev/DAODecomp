// Candidate for 0x00650E50 TakeScreenshotMessage::TakeScreenshotMessage(const TakeScreenshotMessage&).

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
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

class TakeScreenshotMessage : public Messages::Message {
public:
    TakeScreenshotMessage();
    TakeScreenshotMessage(const TakeScreenshotMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~TakeScreenshotMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    bool flag4;
    std::wstring name8;
    std::wstring name24;
    std::wstring name40;
    std::wstring name5c;
};

// FUNCTION: 0x00650E50
TakeScreenshotMessage::TakeScreenshotMessage(const TakeScreenshotMessage& other)
    : Messages::Message(other), flag4(other.flag4), name8(other.name8),
      name24(other.name24), name40(other.name40), name5c(other.name5c)
{
}
