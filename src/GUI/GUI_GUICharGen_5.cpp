#include "SmartData/Attribute.h"
#include "AIMaster.h"
#include "GUI/GUICharGen.h"
#include "CharGenStartAppearanceSceneMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

class CDataArrays {
public:
    void SetObject(int index, int value);
    void SetInteger(int index, int value);
    char pad0[0x20];
    int type20;
    int creator24;
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    char pad1[0x50 - 0x28];
};



class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster1ac;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
// keeps its own GUIPaperdoll: C2118 negative subscript
class GUIPaperdoll {
public:
    void LoadHeadPreset(float preset, bool refresh, bool queue);
};


}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenStartAppearanceSceneMessage,
    &GUI::GUICharGen::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int* msg);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage;
}

// From src/GUI/0x00736860_GUI_GUICharGen_HandleMessage_CharGenSelectRaceMessage.cpp
// FUNCTION: 0x00736860
bool GUI::GUICharGen::HandleMessage_CharGenSelectRaceMessage(int* msg)
{
    int creator = -1;
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* module = g_clientExoApp->GetModule();
        creator = module->attr4.Get();
    }
    if (msg[2] != 0) {
        CDataArrays* ev = new CScriptEvent();
        ev->creator24 = creator;
        ev->SetObject(0, msg[1]);
        ev->type20 = 0x2e;
        ev->SetInteger(0, msg[2]);
        ev->SetInteger(1, 0);
        g_clientExoApp->aiMaster1ac->DeliverNow(creator, creator, 10, ev);
    }
    if (msg[3] != 0) {
        CDataArrays* ev = new CScriptEvent();
        ev->creator24 = creator;
        ev->SetObject(0, msg[1]);
        ev->type20 = 0x2e;
        ev->SetInteger(0, msg[3]);
        ev->SetInteger(1, 1);
        g_clientExoApp->aiMaster1ac->DeliverNow(creator, creator, 10, ev);
    }
    if (msg[4] != 0) {
        RebuildPaperCreature(true);
        if (paperdoll110 != 0) {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From src/GUI/0x0073A560_GUI_GUICharGen_RegisterHandler_CharGenStartAppearanceSceneMessage.cpp
// FUNCTION: 0x0073A560
void GUI::GUICharGen::RegisterHandler_CharGenStartAppearanceSceneMessage()
{
    Handler* h = new Handler;
    if ((CharGenStartAppearanceSceneMessage::GetType::s_guard & 1) == 0) {
        CharGenStartAppearanceSceneMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenStartAppearanceSceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&CharGenStartAppearanceSceneMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
