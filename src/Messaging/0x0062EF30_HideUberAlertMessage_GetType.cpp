// Candidate for 0x0062EF30 HideUberAlertMessage::GetType.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
}

class HideUberAlertMessage {
public:
    void* GetName();
    void* GetType();
    void* Clone();
    void* InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x0062EF30
void* HideUberAlertMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
