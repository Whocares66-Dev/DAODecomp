#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message&);
    static ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}
namespace GUI {
class ShowContainerGUIMessage : public Messages::Message {
public:
    ShowContainerGUIMessage() : Messages::Message() { container = 0; canAddItems = 0; }
    ShowContainerGUIMessage(unsigned int container, unsigned char canAddItems);
    static Messages::Message* Create();
    static Messages::ClassInfo s_classInfo;
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read_UInt(void* stream);
    unsigned int container;
    unsigned char canAddItems;
};
}

