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
    __forceinline void* GetType();
    static ClassInfo s_classInfo;
};
}

class PushGUIScreenMessage : public Messages::GameMessage {
public:
    void* InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

__forceinline void* Messages::GameMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x0051B2A0
void* PushGUIScreenMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        GameMessage::GetType();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1) {
        GameMessage::GetType();
    }
    return &Messages::Message::s_classInfo;
}
