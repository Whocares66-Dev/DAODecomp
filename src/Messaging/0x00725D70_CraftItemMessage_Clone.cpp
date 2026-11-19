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

class CraftItemMessage : public Messages::Message {
public:
    CraftItemMessage(const CraftItemMessage& other) : Messages::Message(other) {
        recipeId = other.recipeId;
        objectId = other.objectId;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned int recipeId;
    unsigned int objectId;
};

// FUNCTION: 0x00725D70
void* CraftItemMessage::Clone()
{
    return new CraftItemMessage(*this);
}
