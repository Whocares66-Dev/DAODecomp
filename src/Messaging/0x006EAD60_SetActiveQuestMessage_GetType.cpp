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
    struct GetType {
        static unsigned int s_guard;
    };
};
}

class SetActiveQuestMessage : public Messages::GameMessage {
public:
    void* GetType();
    void* InitType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x006EAD60
void* SetActiveQuestMessage::GetType()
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
