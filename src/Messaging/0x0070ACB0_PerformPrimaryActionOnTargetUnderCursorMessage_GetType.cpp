// Candidate for 0x0070ACB0 PerformPrimaryActionOnTargetUnderCursorMessage::GetType.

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

class PerformPrimaryActionOnTargetUnderCursorMessage : public Messages::GameMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};

extern unsigned int DAT_00C1D264;

// FUNCTION: 0x0070ACB0
void* PerformPrimaryActionOnTargetUnderCursorMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
