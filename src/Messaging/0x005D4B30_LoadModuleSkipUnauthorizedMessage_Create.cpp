// Candidate for 0x005D4B30 LoadModuleSkipUnauthorizedMessage::Create. Check: python tools/daocheck.py <this file>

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

class LoadModuleSkipUnauthorizedMessage : public Messages::Message {
public:
    LoadModuleSkipUnauthorizedMessage() : Messages::Message() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
    static void* Create();
};

// FUNCTION: 0x005D4B30
void * LoadModuleSkipUnauthorizedMessage::Create()
{
    return new LoadModuleSkipUnauthorizedMessage();
}
