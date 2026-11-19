// Candidate for 0x006211C0 ClearAchievementStatusMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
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

class ClearAchievementStatusMessage : public Messages::Message {
public:
    ClearAchievementStatusMessage(const ClearAchievementStatusMessage& other)
        : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    void* InitTypeX();
    int unk4;
};

// FUNCTION: 0x006211C0
void* ClearAchievementStatusMessage::Clone()
{
    return new ClearAchievementStatusMessage(*this);
}
