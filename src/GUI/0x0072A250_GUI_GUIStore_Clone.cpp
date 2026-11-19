namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    void* Get();
};
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIStore : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
    GUIStore(const GUIStore& other);
    virtual void* Clone();
    char pad0[0xc0];
    SmartData::Attribute attr;
    int pad1[0x2c];
    bool HandleMessage_PartyBackpackChangedMessage(void* message);
    bool HandleMessage_StoreChangedMessage(void* msg);
    void RegisterMessageHandlers();
};
}

// FUNCTION: 0x0072A250
void* GUI::GUIStore::Clone()
{
    return new GUIStore(*this);
}
