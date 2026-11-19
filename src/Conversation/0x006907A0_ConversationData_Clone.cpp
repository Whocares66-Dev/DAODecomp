namespace SmartData {
class SmartObject {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
    char pad0[0x58 - 0x04];
};
}

class ConversationData : public SmartData::SmartObject {
public:
    int pad1[(0xE8 - 0x58) / 4];
    ConversationData(const ConversationData& other);
    void* Clone();
};

// FUNCTION: 0x006907A0
void* ConversationData::Clone()
{
    ConversationData* p = new ConversationData(*this);
    return p;
}
