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

class UpdateLanguageSelectionMessage : public Messages::Message {
public:
    UpdateLanguageSelectionMessage() : Messages::Message() {
        unk4 = 0;
    }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    void * GetType2();
    static void * Create();
    static Messages::ClassInfo s_classInfo;
    int unk4;
};

// FUNCTION: 0x006197C0
void * UpdateLanguageSelectionMessage::Create()
{
    return new UpdateLanguageSelectionMessage();
}
