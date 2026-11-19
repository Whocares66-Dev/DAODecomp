// Candidate for 0x00608670 GUI::ShowJournalGUIMessage::InitType.

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void *stream);
};
extern int s_classInfo[1];
}

namespace GUI {
class ShowJournalGUIMessage : public Messages::Message {
public:
    virtual void * GetType();
    virtual void * InitType();
};
}

struct ClassInfoStub {
    void *parent;
};

extern unsigned int DAT_00C33280;
extern ClassInfoStub DAT_00BFB4F0;
extern ClassInfoStub DAT_00BF0C2C;

// FUNCTION: 0x00608670
void * GUI::ShowJournalGUIMessage::InitType()
{
    if ((DAT_00C33280 & 1) == 0) {
        DAT_00C33280 = DAT_00C33280 | 1;
        DAT_00BFB4F0.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}
