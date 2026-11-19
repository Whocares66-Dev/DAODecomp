// Candidate for 0x004B2840 UpdateGameMessage::GetType.

namespace Messages {
class Message {
public:
    static char s_classInfo[0x0];
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
    // sizeof = 0x4
};
}

class UpdateGameMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

extern int DAT_00C2B418;
extern void * DAT_00BF3FB8;
extern char DAT_00BF3FB4[];

// FUNCTION: 0x004B2840
void * UpdateGameMessage::GetType()
{
    if ((DAT_00C2B418 & 1) == 0) {
        DAT_00C2B418 |= 1;
        DAT_00BF3FB8 = &Messages::Message::s_classInfo;
    }
    return (void *)DAT_00BF3FB4;
}
