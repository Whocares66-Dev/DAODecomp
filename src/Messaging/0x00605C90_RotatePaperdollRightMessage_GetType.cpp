// Candidate for 0x00605C90 RotatePaperdollRightMessage::GetType.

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

class RotatePaperdollRightMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void *stream);
};

struct ClassInfoStub {
    void *parent;
};

extern unsigned int DAT_00C331B4;
extern ClassInfoStub DAT_00BFB214;
extern ClassInfoStub DAT_00BF0C2C;
extern ClassInfoStub DAT_00BFB210;

// FUNCTION: 0x00605C90
void * RotatePaperdollRightMessage::GetType()
{
    if ((DAT_00C331B4 & 1) == 0) {
        DAT_00C331B4 = DAT_00C331B4 | 1;
        DAT_00BFB214.parent = &DAT_00BF0C2C;
    }
    return &DAT_00BFB210;
}
