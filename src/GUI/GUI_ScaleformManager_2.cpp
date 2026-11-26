#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUICursorRightButtonDownMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)

extern int DAT_00C3139C;
extern int DAT_00BF64F0;
extern int DAT_00BF64EC;
extern int DAT_00BF0440;

inline Messages::Private::MessageHandler::MessageHandler() {}

// This entry point supplements the minimal receiver declaration in the shared header.

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager,
    GUICursorRightButtonDownMessage,
    &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorRightButtonDownMessage&);
        bool (__thiscall *address)(void*, void*);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage;
    scaleformHandlerFn = fn.address;
}

extern unsigned int DAT_00C1D264;

// From src/GUI/0x00511990_GUI_ScaleformManager_HideMovie.cpp
// FUNCTION: 0x00511990
void GUI::ScaleformManager::HideMovie(const ECBase::ECString& name) {
    GuiMovie* movie = FindMovie(name);
    if (movie != 0) {
        int pos[2];
        pos[0] = 0;
        pos[1] = 0;
        movie->SendMouseMove(pos, 0);
        movie->Step(0.0f, 0.0f, false);
        movie->SetActive(false);
    }
}

// From src/GUI/0x005119F0_GUI_ScaleformManager_PlayOutro.cpp
// FUNCTION: 0x005119F0
void GUI::ScaleformManager::PlayOutro(const ECBase::ECString& name) {
    GuiMovie* movie = FindMovie(name);
    if (movie != 0) {
        GFxValue result;
        GFxValue arg(L"Outro");
        movie->Invoke("_root.PlayScene", &result, &arg, 1);
        movie->outroStarted = true;
    }
}

// From src/GUI/0x00512FD0_GUI_ScaleformManager_RegisterHandler_GUICursorRightButtonDownMessage.cpp
// FUNCTION: 0x00512FD0
void GUI::ScaleformManager::RegisterHandler_GUICursorRightButtonDownMessage() {
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h = new (h) Handler();
    } else {
        h = 0;
    }
    if ((GUICursorRightButtonDownMessage::GetType::s_guard & 1) == 0) {
        GUICursorRightButtonDownMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUICursorRightButtonDownMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x00517C20_GUI_ScaleformManager_RegisterClass.cpp
// FUNCTION: 0x00517C20
int GUI::ScaleformManager::RegisterClass() {
    int r = 1;
    if ((DAT_00C3139C & r) == 0) {
        DAT_00C3139C = DAT_00C3139C | r;
        DAT_00BF64F0 = (int)&DAT_00BF0440;
    }
    if (DAT_00BF64EC == -1) {
        GUI::ScaleformManager::RegisterMessageHandlers();
    }
    else { return r; }
}
