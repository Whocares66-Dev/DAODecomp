// Candidate for 0x0077DAF0 AcceptChantersQuestMessage::GetName.
#include <stdlib.h>

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class AcceptChantersQuestMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    int field4;
};

// FUNCTION: 0x0077DAF0
void * AcceptChantersQuestMessage::GetName()
{
    static std::wstring s_name(L"AcceptChantersQuestMessage");
    return &s_name;
}
