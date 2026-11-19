// Candidate for 0x004E4230 RimLoadedMessage::GetType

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
    static ClassInfo s_classInfo;
};
}

class RimLoadedMessage : public Messages::GameMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x004E4230
void* RimLoadedMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        {
            static unsigned int s_guard;
            if ((s_guard & 1) == 0) {
                s_guard = s_guard | 1;
                Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
            }
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
