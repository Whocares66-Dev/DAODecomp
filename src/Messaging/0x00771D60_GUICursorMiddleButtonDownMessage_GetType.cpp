// Candidate for 0x00771D60 GUICursorMiddleButtonDownMessage::GetType.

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

class GUICursorMiddleButtonDownMessage : public Messages::GameMessage {
public:
    void* GetName();
    void vf1C();
    void vf20();
    void vf24();
    void vf28();
    void* GetType();
    void* Clone();
    void* InitType();
    static Messages::ClassInfo s_classInfo;
};

extern unsigned int DAT_00C1D264;

// FUNCTION: 0x00771D60
void* GUICursorMiddleButtonDownMessage::GetType()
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
