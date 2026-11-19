// Candidate for 0x004B26B0 InstallContentMessage::GetType.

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

class InstallContentMessage : public Messages::Message {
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

extern unsigned int DAT_00C2B404;
extern ClassInfoStub DAT_00BF3EC8;
extern ClassInfoStub DAT_00BF0C2C;
extern int DAT_00BF3EC4[1];

// FUNCTION: 0x004B26B0
void * InstallContentMessage::GetType()
{
    if ((DAT_00C2B404 & 1) == 0) {
        DAT_00C2B404 = DAT_00C2B404 | 1;
        DAT_00BF3EC8.parent = &DAT_00BF0C2C;
    }
    return &DAT_00BF3EC4;
}
