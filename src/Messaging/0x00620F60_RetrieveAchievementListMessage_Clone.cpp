namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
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

// FUNCTION: 0x00620F60
void * RetrieveAchievementListMessage::Clone()
{
    return new RetrieveAchievementListMessage(*this);
}
