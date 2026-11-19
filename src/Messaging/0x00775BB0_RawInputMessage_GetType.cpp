// Candidate for 0x00775BB0 RawInputMessage::GetType.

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
};
}

class RawInputMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00775BB0
void* RawInputMessage::GetType()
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
