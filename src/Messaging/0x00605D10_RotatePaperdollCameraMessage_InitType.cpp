// Candidate for 0x00605D10 RotatePaperdollCameraMessage::InitType.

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

class RotatePaperdollCameraMessage : public Messages::Message {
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

extern unsigned int DAT_00C331B8;
extern ClassInfoStub DAT_00BFB248;
extern ClassInfoStub DAT_00BF0C2C;

// FUNCTION: 0x00605D10
void * RotatePaperdollCameraMessage::InitType()
{
    if ((DAT_00C331B8 & 1) == 0) {
        DAT_00C331B8 = DAT_00C331B8 | 1;
        DAT_00BFB248.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}
