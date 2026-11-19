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
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

class LoadExternalSaveMessage : public Messages::GameMessage {
public:
    void * GetType();
    struct GetType {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

__forceinline void LinkGameMessageParent()
{
    if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x005D43E0
void * LoadExternalSaveMessage::GetType()
{
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0) {
        LoadExternalSaveMessage::GetType::s_guard = LoadExternalSaveMessage::GetType::s_guard | 1;
        LinkGameMessageParent();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
