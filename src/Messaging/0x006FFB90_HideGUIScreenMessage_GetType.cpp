// Candidate for 0x006FFB90 HideGUIScreenMessage::GetType.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    virtual void* GetType();
    static ClassInfo s_classInfo;
};
}

__forceinline void* Messages::GameMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

class HideGUIScreenMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x006FFB90
void* HideGUIScreenMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        Messages::GameMessage::GetType();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
