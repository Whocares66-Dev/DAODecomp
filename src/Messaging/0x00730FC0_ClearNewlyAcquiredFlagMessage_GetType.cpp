// Candidate for 0x00730FC0 ClearNewlyAcquiredFlagMessage::GetType.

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

class ClearNewlyAcquiredFlagMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00730FC0
void* ClearNewlyAcquiredFlagMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
