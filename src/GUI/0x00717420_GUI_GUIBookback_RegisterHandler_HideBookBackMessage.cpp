namespace GUI {
class BaseA { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); int a; };
class BaseB { public: virtual void OnNotified(void* attribute); int b[4]; };
class BaseC { public: virtual void fc(); };
class BaseD { public: virtual void fd(); int d[0x1f + 8]; };

class GUIScene : public BaseA, public BaseB, public BaseC, public BaseD {
public:
    GUIScene(const GUIScene& other);
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
    void Close();
    static void* GetClassInfo();
};

class GUIBookback : public GUI::GUIScene {
public:
    GUIBookback(const GUIBookback& other);
    virtual ~GUIBookback();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    bool HandleMessage_HideBookBackMessage(void* message);
    void RegisterHandler_HideBookBackMessage();
};
}

namespace Messages {
namespace Private {
template <class C, class M> class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (C::*f)(void*)) : handler(f) {}
    virtual ~MemberFunctionMessageHandler();
    virtual bool Handle(void* message);
    bool (C::*handler)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(void* guiClassInfo, void* msgClassInfo, void* handler);
};

class HideBookBackMessage;

extern "C" void* operator_new(unsigned int size);

extern int DAT_00C36248;
extern int DAT_00C3626C;
extern int DAT_00C082E4;
extern int DAT_00C082E8;
extern int DAT_00C082EC;
extern int DAT_00C082F0;
extern int DAT_00BF0C2C;

// FUNCTION: 0x00717420
void GUI::GUIBookback::RegisterHandler_HideBookBackMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, int>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, int>(&GUI::GUIBookback::HandleMessage_HideBookBackMessage);
    if ((DAT_00C36248 & 1) == 0) {
        DAT_00C36248 = DAT_00C36248 | 1;
        DAT_00C082E8 = (int)&DAT_00BF0C2C;
    }
    if ((DAT_00C3626C & 1) == 0) {
        DAT_00C3626C = DAT_00C3626C | 1;
        DAT_00C082F0 = (int)GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&DAT_00C082EC, &DAT_00C082E4, h);
}
