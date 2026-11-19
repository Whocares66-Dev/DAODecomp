namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class RetrieveAchievementListMessage : public Messages::Message {
public:
    RetrieveAchievementListMessage() {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message * Create();
};

// FUNCTION: 0x006209D0
Messages::Message * RetrieveAchievementListMessage::Create()
{
    return new RetrieveAchievementListMessage();
}
