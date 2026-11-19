void* __cdecl operator_new(unsigned int size);

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad0[1];
};
}

namespace GUI {

class Base8 {
public:
    virtual void OnNotified(void* attribute);
    int pad0[4];
};

class Base1c {
public:
    virtual void Slot0();
};

class Base20 {
public:
    virtual void Slot0();
    int pad0[39];
};

class GUIScene : public Messages::MessageReceiver, public Base8, public Base1c, public Base20 {
public:
    GUIScene(const GUIScene& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void OnNotified(void* attribute);
    virtual ~GUIScene();
};

class GUIConversation : public GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIConversation();
    virtual void OnShow();
};

}

// FUNCTION: 0x007338B0
void* GUI::GUIConversation::Clone()
{
    return new GUIConversation(*this);
}
