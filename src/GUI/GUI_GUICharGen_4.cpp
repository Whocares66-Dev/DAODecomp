#include "SmartData/Attribute.h"
#include "AIMaster.h"
#include "GUI/GUICharGen.h"
#include "ImportHeroMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

class CDataArrays {
public:
    void SetObject(int index, int value);
    void SetInteger(int index, int value);
    char pad0[0x20];
    int unk20;
    int unk24;
    char pad1[0x28];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
};



class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field4;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster1ac;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {

// keeps its own GUIPaperdoll: C2039 'LoadHeadPreset' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll {
public:
    void LoadHeadPreset(float preset, bool refresh, bool queue);
};



}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, ImportHeroMessage,
    &GUI::GUICharGen::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(const ImportHeroMessage& msg);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGen::HandleMessage_ImportHeroMessage;
}

// From src/GUI/0x00736760_GUI_GUICharGen_HandleMessage_CharGenSelectGenderMessage.cpp
// FUNCTION: 0x00736760
bool GUI::GUICharGen::HandleMessage_CharGenSelectGenderMessage(int* msg)
{
    int value = -1;
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* m = g_clientExoApp->GetModule();
        value = m->field4.Get();
    }
    CDataArrays* ev = new CScriptEvent();
    ev->unk24 = value;
    ev->SetObject(0, msg[1]);
    ev->unk20 = 0x36;
    ev->SetInteger(0, msg[3]);
    g_clientExoApp->aiMaster1ac->DeliverNow(value, value, 10, ev);
    if (msg[4] != 0) {
        RebuildPaperCreature(0);
        if (paperdoll110 != 0) {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From src/GUI/0x00738A20_GUI_GUICharGen_RegisterHandler_ImportHeroMessage.cpp
// FUNCTION: 0x00738A20
void GUI::GUICharGen::RegisterHandler_ImportHeroMessage()
{
    Handler* h = new Handler;
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0) {
        ImportHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ImportHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ImportHeroMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
