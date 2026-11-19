struct ClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class ShowInventoryGUIMessage : public Messages::Message {
public:
    ShowInventoryGUIMessage() {
        unk4 = false;
        unk8 = 0;
        unkC = false;
    }
    static void* Create();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* ar);
    virtual void* GetName();
    bool unk4;
    int unk8;
    bool unkC;
    static ClassInfo s_classInfo;
};
}

// FUNCTION: 0x00606FA0
void* GUI::ShowInventoryGUIMessage::Create()
{
    GUI::ShowInventoryGUIMessage* p = new GUI::ShowInventoryGUIMessage();
    return p;
}
