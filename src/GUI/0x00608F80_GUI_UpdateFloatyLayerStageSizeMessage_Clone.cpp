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
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class UpdateFloatyLayerStageSizeMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read(void* ar);
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00608F80
void* GUI::UpdateFloatyLayerStageSizeMessage::Clone()
{
    return new UpdateFloatyLayerStageSizeMessage(*this);
}
