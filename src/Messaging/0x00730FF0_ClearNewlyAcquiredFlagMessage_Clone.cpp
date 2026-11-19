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

class ClearNewlyAcquiredFlagMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int field4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00730FF0
void* ClearNewlyAcquiredFlagMessage::Clone()
{
    return new ClearNewlyAcquiredFlagMessage(*this);
}
