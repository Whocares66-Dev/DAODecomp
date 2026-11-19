// Candidate for 0x00620A30 RetrieveAchievementInfoMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class RetrieveAchievementInfoMessage : public Messages::Message {
public:
    RetrieveAchievementInfoMessage() : Messages::Message() {
        unk4 = 0;
    }
    RetrieveAchievementInfoMessage(const RetrieveAchievementInfoMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    int unk4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00620A30
void* RetrieveAchievementInfoMessage::Create()
{
    return new RetrieveAchievementInfoMessage();
}
