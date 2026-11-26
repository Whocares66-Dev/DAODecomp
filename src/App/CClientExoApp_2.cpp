#include "CClientExoApp.h"
#include "ResumeGameMessage.h"  // verified class header (tools/adopt.py)
#include "GameModeController.h"
#include <xmmintrin.h>
#include "SoundManager.h"
#include "GameMode.h"
#include "CCModule.h"
#include "CCPlayer.h"
#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "GUIDialogResultMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

extern char DAT_00B59409;

class CGameObjectArray {
public:
    char GetGameObject(int id, unsigned int* out);
};

namespace Messages {


bool Send(void* msg, void* proxy);
}

class SaveLoadProxy;

struct Quat4 {
    float x, y, z, w;
};

__declspec(align(16)) struct Vec4a {
    float x, y, z, w;
};

__declspec(align(16)) struct ListenerFrame {
    Quat4 orient;
    Vec4a vel;
    Vec4a pos;
};




// Body of CClientExoApp::GetCamera (0x005D5000), a callee defined earlier in this file.
void* CClientExoApp::GetCamera()
{
    GameModeController* gmc = gameModeController;
    if (gmc != 0) {
        GameMode* mode = gmc->currentModeObject;
        if (mode != 0) {
            return mode->cameraRig;
        }
    }
    return 0;
}

// Body of CClientExoApp::GetControlledCreature (0x005D5CC0), a callee defined earlier in this file.
CCCreature* CClientExoApp::GetControlledCreature()
{
    return (CCCreature*)(GetCreatureById(GetControlledCreatureId()));
}

class CCreature {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
};

// The legacy registry header names its send facade Messages, which is also
// the namespace used by the message handler headers.

// Registration is a thiscall entry point; the receiver declarations come
// from MemberFunctionMessageHandler.h.

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<::CClientExoApp, GUIDialogResultMessage, &::CClientExoApp::HandleMessage> DialogHandler;
inline DialogHandler* ConstructHandler(void* storage, bool (CClientExoApp::*fn)(const GUIDialogResultMessage&))
{
    typedef bool (CClientExoApp::*HandlerPointer)(const GUIDialogResultMessage&);
    DialogHandler* h = new (storage) DialogHandler();
    *reinterpret_cast<HandlerPointer*>(&h->handlerFn) = fn;
    return h;
}

// From src/App/0x005D4A50_CClientExoApp_StaticClassInfo.cpp
// FUNCTION: 0x005D4A50
DAO_IMPLEMENT_CLASS_INFO(CClientExoApp, SmartData::SmartObject::StaticClassInfo())

// From src/App/0x005D5840_CClientExoApp_GetGameObjectById.cpp
// FUNCTION: 0x005D5840
CGameObject* CClientExoApp::GetGameObjectById(unsigned int id)
{
    unsigned int obj = 0;
    unsigned char r = objectArray->GetGameObject(id, &obj);
    unsigned char d = r - DAT_00B59409;
    return (CGameObject*)(d ? 0 : obj);
}

// From src/App/0x005D5FD0_CClientExoApp_SendResumeGame.cpp
// FUNCTION: 0x005D5FD0
void SendResumeGame()
{
    g_clientExoApp->unk204 = 1;
    ResumeGameMessage msg;
    SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
}

// From src/App/0x005D6610_CClientExoApp_UpdateSoundListener.cpp
// FUNCTION: 0x005D6610
void CClientExoApp::UpdateSoundListener()
{
    ListenerFrame f;
    f.pos.x = 0.0f;
    f.pos.y = 0.0f;
    f.pos.z = 0.0f;

    int mode = gameModeController->GetGameMode();
    float* p1;
    float* p2;
    if (mode == 9 || mode == 8 || mode == -1) {
        SoundManager::Get()->SetListenerPosition(&f.pos.x, 0);
        goto flush;
    } else {
        if (mode == 5 || mode == 4) {
            goto flush;
        }

        f.vel.x = 0.0f;
        f.vel.y = 0.0f;
        f.vel.z = 0.0f;
        f.orient.x = 0.0f;
        f.orient.y = 0.0f;
        f.orient.z = 0.0f;
        f.orient.w = 1.0f;
        bool moved = false;

        void* cam = GetCamera();
        if (cam != 0) {
            *(__m128*)&f.pos = *(__m128*)((char*)cam + 0x70);
            if (mode != 6 && mode != 12) {
                void* creature = GetControlledCreature();
                if (creature != 0) {
                    *(__m128*)&f.vel = *(__m128*)((char*)creature + 0x120);
                    f.vel.z = f.vel.z + 1.7999999523162842;
                    moved = true;
                }
            }
            f.orient.x = *(float*)((char*)cam + 0x90);
            f.orient.y = *(float*)((char*)cam + 0x94);
            f.orient.z = *(float*)((char*)cam + 0x98);
            f.orient.w = *(float*)((char*)cam + 0x9c);
            SoundManager::Get()->SetListenerOrientationFromQuat(&f.orient.x);
        }
        SoundManager::Get()->SetListenerPosition(&f.pos.x, moved ? &f.vel.x : 0);
    }
flush:
    SoundManager::Get()->FlushListenerPosition();
}

// From src/App/0x005D6C40_CClientExoApp_RaiseModulePresave.cpp
// FUNCTION: 0x005D6C40
void CClientExoApp::RaiseModulePresave()
{
    CCreature* creature = (CCreature *)(player->GetControlledCreature());
    if (creature != 0) {
        CScriptEvent* ev = new CScriptEvent();
        ev->type = 0x3e;
        ev->creator = creature->attr4.Get();
        if (aiMaster != 0) {
            if (GetModule() != 0) {
                CCModule* m = GetModule();
                aiMaster->DeliverNow(player->playerId, m->CGameObject_data.Get(), 10, ev);
            }
        }
    }
}

// From src/App/0x005DB540_CClientExoApp_RegisterHandler_GUIDialogResultMessage.cpp
// FUNCTION: 0x005DB540
void CClientExoApp::RegisterHandler_GUIDialogResultMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<::CClientExoApp, GUIDialogResultMessage, &::CClientExoApp::HandleMessage> H;
    H* h = (H*)::operator new(0x10);
    if (h != 0) {
        h = ConstructHandler(h, &CClientExoApp::HandleMessage_GUIDialogResultMessage);
    } else {
        h = 0;
    }
    if (!(GUIDialogResultMessage::GetType::s_guard & 1)) {
        GUIDialogResultMessage::GetType::s_guard |= 1;
        GUIDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register((unsigned int*)CClientExoApp::StaticClassInfo(), (unsigned int*)&GUIDialogResultMessage::s_classInfo, (unsigned int)h);
}
