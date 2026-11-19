// Candidate for 0x00774410 ApplyPartyPickerChangesMessage::GetType.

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

class ApplyPartyPickerChangesMessage : public Messages::GameMessage {
public:
    void* GetType();
    static Messages::ClassInfo s_classInfo;
};

extern unsigned int DAT_00C1D264;
extern unsigned int DAT_00C341B4;

// FUNCTION: 0x00774410
void* ApplyPartyPickerChangesMessage::GetType()
{
    if ((DAT_00C341B4 & 1) == 0) {
        DAT_00C341B4 = DAT_00C341B4 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
