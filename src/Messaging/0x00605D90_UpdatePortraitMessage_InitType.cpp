// Candidate for 0x00605D90 UpdatePortraitMessage::InitType.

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

class UpdatePortraitMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

struct ClassInfoStub {
    void *parent;
};

extern unsigned int DAT_00C331BC;
extern ClassInfoStub DAT_00BFB274;
extern ClassInfoStub DAT_00BF0C2C;

// FUNCTION: 0x00605D90
void * UpdatePortraitMessage::InitType()
{
    if ((DAT_00C331BC & 1) == 0) {
        DAT_00C331BC = DAT_00C331BC | 1;
        DAT_00BFB274.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}
