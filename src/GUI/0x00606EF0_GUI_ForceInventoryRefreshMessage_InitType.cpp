// Candidate for 0x00606EF0 GUI::ForceInventoryRefreshMessage::InitType.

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
class ForceInventoryRefreshMessage : public Messages::Message {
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

extern unsigned int DAT_00C33210;
extern ClassInfoStub DAT_00BFB478;
extern ClassInfoStub DAT_00BF0C2C;

// FUNCTION: 0x00606EF0
void * GUI::ForceInventoryRefreshMessage::InitType()
{
    if ((DAT_00C33210 & 1) == 0) {
        DAT_00C33210 = DAT_00C33210 | 1;
        DAT_00BFB478.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}
