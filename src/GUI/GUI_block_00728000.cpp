#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include "GUI/GUIStore.h"
#include "StoreChangedMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace GUI {
class GUIFadeToBlackLoading {
public:
    int pad0[0x30];      // 0x00..0xBF
    bool unkC0;          // 0xC0
    bool HandleMessage_FadeCompleteMessage(int message);
};
}

namespace GUI {
class Loader {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void GetText(const ECBase::ECString& out);
};

}
namespace GUI {


class GUICustomLoading : public GUIScene {
public:
    Loader loader0C0;
    void Close();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, StoreChangedMessage,
    &GUI::GUIStore::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Callback)(const ::StoreChangedMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIStore::HandleMessage_StoreChangedMessage;
}

class CClientExoApp {
public:
    void SetPaused(unsigned int paused, int unk);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {


class GUIPartyPicker : public GUIScene {
public:
    unsigned char paused;
    void Close();
};
}

// From src/GUI/0x007281B0_GUI_GUIFadeToBlackLoading_HandleMessage_FadeCompleteMessage.cpp
// FUNCTION: 0x007281B0
bool GUI::GUIFadeToBlackLoading::HandleMessage_FadeCompleteMessage(int message)
{
    return unkC0 = true;
}

// From src/GUI/0x007281D0_GUI_GUICustomLoading_Close.cpp
// FUNCTION: 0x007281D0
void GUI::GUICustomLoading::Close()
{
    GUIScene::Close();
    loader0C0.GetText(L"");
}

// From src/GUI/0x00729BC0_GUI_GUIStore_RegisterHandler_StoreChangedMessage.cpp
// FUNCTION: 0x00729BC0
void GUI::GUIStore::RegisterHandler_StoreChangedMessage()
{
    Handler* h = new Handler;
    if ((StoreChangedMessage::GetType::s_guard & 1) == 0) {
        StoreChangedMessage::GetType::s_guard |= 1;
        StoreChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&StoreChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x0072B550_GUI_GUIPartyPicker_Close.cpp
// FUNCTION: 0x0072B550
void GUI::GUIPartyPicker::Close()
{
    GUI::GUIScene::Close();
    g_clientExoApp->SetPaused(paused, 0);
}
