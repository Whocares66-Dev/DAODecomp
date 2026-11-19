// Candidate for 0x00607020 GUI::HideInventoryGUIMessage::Create. Check: python tools/daocheck.py <this file>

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

namespace GUI {
class HideInventoryGUIMessage : public Messages::Message {
public:
    HideInventoryGUIMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::Message* Create();
};
}

// FUNCTION: 0x00607020
Messages::Message* GUI::HideInventoryGUIMessage::Create()
{
    return new HideInventoryGUIMessage();
}
