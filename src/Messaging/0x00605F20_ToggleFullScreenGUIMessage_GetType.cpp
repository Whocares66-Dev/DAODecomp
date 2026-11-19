// Candidate for 0x00605F20 ToggleFullScreenGUIMessage::GetType.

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
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00605F20
void* ToggleFullScreenGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
