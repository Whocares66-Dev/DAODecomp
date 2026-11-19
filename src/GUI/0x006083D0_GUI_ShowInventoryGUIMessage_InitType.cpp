// Candidate for 0x006083D0 GUI::ShowInventoryGUIMessage::InitType.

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
class ShowInventoryGUIMessage : public Messages::Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
};
}

struct ClassInfoStub {
    void *parent;
};

extern unsigned int DAT_00C33238;
extern ClassInfoStub DAT_00BFB4E0;
extern ClassInfoStub DAT_00BF0C2C;

// FUNCTION: 0x006083D0
void * GUI::ShowInventoryGUIMessage::InitType()
{
    if ((DAT_00C33238 & 1) == 0) {
        DAT_00C33238 = DAT_00C33238 | 1;
        DAT_00BFB4E0.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}
