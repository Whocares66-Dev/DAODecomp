struct ClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class ShowInventoryGUIMessage : public Messages::Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

// FUNCTION: 0x00608320
void * GUI::ShowInventoryGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        GUI::ShowInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ShowInventoryGUIMessage::s_classInfo;
}
