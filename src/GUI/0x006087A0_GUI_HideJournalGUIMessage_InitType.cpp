// Candidate for 0x006087A0 GUI::HideJournalGUIMessage::InitType.

namespace Messages {
struct Message;
}

struct ClassInfoNode {
    void* unk0;
    const void* parent;
};

namespace GUI {
class HideJournalGUIMessage {
public:
    void InitType();
    static ClassInfoNode s_classInfo;
};
}

extern unsigned int DAT_00c332a4;
extern ClassInfoNode DAT_00bf0c2c;

// FUNCTION: 0x006087A0
void GUI::HideJournalGUIMessage::InitType()
{
    if ((DAT_00c332a4 & 1) == 0) {
        DAT_00c332a4 = DAT_00c332a4 | 1;
        GUI::HideJournalGUIMessage::s_classInfo.parent = &DAT_00bf0c2c;
    }
}
