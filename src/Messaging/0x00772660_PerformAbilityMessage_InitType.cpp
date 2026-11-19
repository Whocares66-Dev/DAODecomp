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

class PerformAbilityMessage : public Messages::GameMessage {
public:
    void* InitType();
    static Messages::ClassInfo s_classInfo;
};

extern unsigned int DAT_00C1D264;
extern unsigned int DAT_00C360C4;

// FUNCTION: 0x00772660
void* PerformAbilityMessage::InitType()
{
    if ((DAT_00C360C4 & 1) == 0) {
        DAT_00C360C4 = DAT_00C360C4 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}
