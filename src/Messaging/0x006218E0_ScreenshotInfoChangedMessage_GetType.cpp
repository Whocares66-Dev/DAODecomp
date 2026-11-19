// Candidate for 0x006218E0 ScreenshotInfoChangedMessage::GetType.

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

class ScreenshotInfoChangedMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x006218E0
void* ScreenshotInfoChangedMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
