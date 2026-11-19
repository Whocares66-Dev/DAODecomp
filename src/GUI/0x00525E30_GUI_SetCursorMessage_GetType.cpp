// Candidate for 0x00525E30 GUI::SetCursorMessage::GetType.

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
    static ClassInfoNode* GetType();
    static ClassInfoNode s_classInfo;
};
}

extern unsigned int DAT_00c31628;
extern ClassInfoNode DAT_00bf0c2c;

// FUNCTION: 0x00525E30
ClassInfoNode* GUI::SetCursorMessage::GetType()
{
    if ((DAT_00c31628 & 1) == 0) {
        DAT_00c31628 = DAT_00c31628 | 1;
        GUI::SetCursorMessage::s_classInfo.parent = &DAT_00bf0c2c;
    }
    return &GUI::SetCursorMessage::s_classInfo;
}
