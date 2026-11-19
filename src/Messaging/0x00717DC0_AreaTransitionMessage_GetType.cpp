namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
    __forceinline static void GetType() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
    }
};
}

class AreaTransitionMessage : public Messages::GameMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00717DC0
void* AreaTransitionMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        Messages::GameMessage::GetType();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
