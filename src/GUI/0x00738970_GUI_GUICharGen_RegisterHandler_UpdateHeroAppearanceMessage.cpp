#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#include "UpdateHeroAppearanceMessage.h"  // verified class header (tools/adopt.py)
#include <string.h>

namespace Messages {
class MessageRegistry {
public:
    void Register(void* a, void* b, void* handler);
};
}
namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
}

// Registration members supplement the receiver overloads in the shared header.
namespace Registration {
class GUICharGen {
public:
    void RegisterHandler_UpdateHeroAppearanceMessage();
    bool HandleMessage_UpdateHeroAppearanceMessage(const UpdateHeroAppearanceMessage&);
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    UpdateHeroAppearanceMessage, &GUI::GUICharGen::HandleMessage> AppearanceHandler;

template<> inline AppearanceHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::GUICharGen::*Method)(const UpdateHeroAppearanceMessage&);
    Method method = &Registration::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage;
    memcpy(&handlerFn, &method, sizeof(method));
}

extern unsigned DAT_00c369b0;
extern unsigned DAT_00c1d264;
extern unsigned DAT_00c36b48;
extern unsigned DAT_00c369a8;
extern Messages::ClassInfo DAT_00c0b33c;
extern Messages::ClassInfo DAT_00c0b79c;

// FUNCTION: 0x00738970
void Registration::GUICharGen::RegisterHandler_UpdateHeroAppearanceMessage()
{
    AppearanceHandler* h = new AppearanceHandler();
    if ((DAT_00c369b0 & 1) == 0) {
        DAT_00c369b0 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UpdateHeroAppearanceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c36b48 & 1) == 0) {
        DAT_00c36b48 |= 1;
        if ((DAT_00c369a8 & 1) == 0) {
            DAT_00c369a8 |= 1;
            DAT_00c0b33c.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
        }
        DAT_00c0b79c.parent = &DAT_00c0b33c;
    }
    void* gc = &DAT_00c0b79c;
    ((Messages::MessageRegistry*)this)->Register(gc,
                                                 &UpdateHeroAppearanceMessage::s_classInfo, h);
}
