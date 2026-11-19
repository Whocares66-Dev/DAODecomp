namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    static ClassInfo s_classInfo;
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class OpenTechnicalHelpMessage : public Messages::Message {
public:
    static Messages::ClassInfo s_classInfo;
    static void * Create();
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x004B3140
void * OpenTechnicalHelpMessage::Create()
{
    return new OpenTechnicalHelpMessage();
}
