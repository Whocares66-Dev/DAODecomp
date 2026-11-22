// The registry's legacy send facade is separate from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// Import the callback declarations separately from the scene's full layout.
#define GUIBookback GUIBookbackCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIBookback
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
    bool HandleMessage_HideBookBackMessage(const HideBookBackMessage& message);
    void RegisterHandler_HideBookBackMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIBookback, HideBookBackMessage,
    &GUI::GUIBookback::HandleMessage_HideBookBackMessage> BookBackHandler;
template<> inline BookBackHandler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUIBookback::*Callback)(const HideBookBackMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIBookback::HandleMessage_HideBookBackMessage;
}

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
    BookBackHandler* h = new BookBackHandler;
    if ((DAT_00C36248 & 1) == 0) {
        DAT_00C36248 = DAT_00C36248 | 1;
        DAT_00C082E8 = (int)&DAT_00BF0C2C;
    }
    if ((DAT_00C3626C & 1) == 0) {
        DAT_00C3626C = DAT_00C3626C | 1;
        DAT_00C082F0 = (int)GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&DAT_00C082EC), reinterpret_cast<unsigned int*>(&DAT_00C082E4), reinterpret_cast<unsigned int>(h));
}
