// Candidate for 0x00605C70 RotatePaperdollLeftMessage::InitType.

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

class RotatePaperdollLeftMessage : public Messages::Message {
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

extern unsigned int DAT_00C331B0;
extern ClassInfoStub DAT_00BFB1E0;
extern ClassInfoStub DAT_00BF0C2C;

// FUNCTION: 0x00605C70
void * RotatePaperdollLeftMessage::InitType()
{
    if ((DAT_00C331B0 & 1) == 0) {
        DAT_00C331B0 = DAT_00C331B0 | 1;
        DAT_00BFB1E0.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}
