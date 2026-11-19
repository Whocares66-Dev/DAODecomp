void* operator_new(unsigned int size);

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
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class ShowCharGenGUIMessage : public Messages::Message {
public:
    ShowCharGenGUIMessage() : field4(0) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read_UInt(void* stream);
    int field4;
    static Messages::ClassInfo s_classInfo;

    static Messages::Message* Create();
};
}

// FUNCTION: 0x00607200
Messages::Message* GUI::ShowCharGenGUIMessage::Create()
{
    return new ShowCharGenGUIMessage();
}
