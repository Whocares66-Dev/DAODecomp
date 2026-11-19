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
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

class ToggleFullScreenGUIMessage : public Messages::GameMessage {
public:
    void* InitType();
    struct GetType {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00772C80
void* ToggleFullScreenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}
