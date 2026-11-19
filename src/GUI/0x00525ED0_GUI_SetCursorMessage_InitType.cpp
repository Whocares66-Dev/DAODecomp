// Candidate for 0x00525ED0 GUI::SetCursorMessage::InitType.

namespace Messages {
struct Message;
}

struct ClassInfoNode {
    void* unk0;
    const void* parent;
};

namespace GUI {
class SetCursorMessage {
public:
    void InitType();
    static ClassInfoNode s_classInfo;
};
}

extern unsigned int DAT_00c31628;
extern ClassInfoNode DAT_00bf0c2c;

// FUNCTION: 0x00525ED0
void GUI::SetCursorMessage::InitType()
{
    if ((DAT_00c31628 & 1) == 0) {
        DAT_00c31628 = DAT_00c31628 | 1;
        GUI::SetCursorMessage::s_classInfo.parent = &DAT_00bf0c2c;
    }
}
