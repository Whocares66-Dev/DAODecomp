// Candidate for 0x007FBC70 UpdatePaperDollFromSeededCharacterMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class UpdatePaperDollFromSeededCharacterMessage : public Messages::Message {
public:
    UpdatePaperDollFromSeededCharacterMessage() : Messages::Message() {
        unk4 = 0;
    }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    static void * Create();
    int unk4;
};

// FUNCTION: 0x007FBC70
void * UpdatePaperDollFromSeededCharacterMessage::Create()
{
    return new UpdatePaperDollFromSeededCharacterMessage();
}
