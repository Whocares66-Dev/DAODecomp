// best attempt, score 4 (0 = match), Claude Sonnet 5.5: NAME: 0x004C2510 std::wstring::wstring_copy cannot be right because it is the wstring copy constructor (called on this+4 inside a constructor with EH state; it can only be written as `name(text)`). 0 bytes differ otherwise.
namespace std {
struct wstring {
    wstring(const wstring& source);
    ~wstring();
    int pad[4];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void *stream);
};
}

class PushGUIScreenMessage : public Messages::Message {
public:
    PushGUIScreenMessage(const std::wstring& text);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~PushGUIScreenMessage();
    virtual void Read_UInt(void *stream);
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    std::wstring name;
};

// FUNCTION: 0x0051B200
PushGUIScreenMessage::PushGUIScreenMessage(const std::wstring& text) : name(text)
{
}
