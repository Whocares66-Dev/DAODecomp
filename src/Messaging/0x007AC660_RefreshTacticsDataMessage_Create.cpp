namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class RefreshTacticsDataMessage : public Messages::GameMessage {
public:
    RefreshTacticsDataMessage() : Messages::GameMessage() {
        unk4 = 0;
    }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    static void * Create();
    int unk4;
};

// FUNCTION: 0x007AC660
void * RefreshTacticsDataMessage::Create()
{
    return new RefreshTacticsDataMessage();
}
