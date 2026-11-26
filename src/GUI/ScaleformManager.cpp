#include "GUI/ScaleformManager.h"
#include "StopMovieMessage.h"
#include "GFxMovieView.h"
#include "PlayMovieMessage.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)

extern int DAT_00C3139C;
extern int DAT_00BF64F0;
extern Messages::ClassInfo DAT_00BF64EC;
extern int DAT_00BF0440;

// GuiMovie has no header yet: the two members this calls.
class GuiMovie {
public:
    void SyncButtons(bool left, bool middle, bool right, int* pos);  // 0x00518BD0
    void FinishSceneFromGame();  // 0x00518CD0
};

// The shared header describes only the receiver's callback overloads.
using Messages::ClassInfo;

namespace GUI {

}

ClassInfo StopMovieMessage::s_classInfo;
unsigned int StopMovieMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}

// From src/GUI/0x00510930_GUI_ScaleformManager_MapKeyCode.cpp

// FUNCTION: 0x00510930
int GUI::ScaleformManager::MapKeyCode(int key) {
    static int s_keyMap[30];
    if (key - 0x41U > 0x19U && key - 0x70U > 0xeU && key - 0x60U > 9U) {
        int i = 0;
        int k = s_keyMap[0];
        while (k != 0) {
            if (key == k) {
                return s_keyMap[2 * i + 1];
            }
            i++;
            k = s_keyMap[2 * i];
        }
    }
    return key;
}

// From src/GUI/0x005117C0_GUI_ScaleformManager_HasMovie.cpp
// FUNCTION: 0x005117C0
bool GUI::ScaleformManager::HasMovie(const ECBase::ECString& name) {
    return FindMovie(name) != 0;
}

// From src/GUI/0x00511A50_GUI_ScaleformManager_HandleMessage_StopMovieMessage.cpp
// FUNCTION: 0x00511A50
bool GUI::ScaleformManager::HandleMessage_StopMovieMessage(const ::StopMovieMessage& message) {
    StopMovie(message.text);
    return true;
}

// From src/GUI/0x00512960_GUI_ScaleformManager_HandleMessage_GUICursorLeftButtonDownMessage.cpp
// FUNCTION: 0x00512960
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage(const ::GUICursorLeftButtonDownMessage& message) {
    DispatchMouseDown(0, false);
    return true;
}

// From src/GUI/0x00512970_GUI_ScaleformManager_HandleMessage_GUICursorLeftButtonUpMessage.cpp
// FUNCTION: 0x00512970
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage(const ::GUICursorLeftButtonUpMessage& message) {
    DispatchMouseUp(0);
    return true;
}

// From src/GUI/0x00512980_GUI_ScaleformManager_HandleMessage_GUICursorLeftButtonDblClickMessage.cpp
// FUNCTION: 0x00512980
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage(const ::GUICursorLeftButtonDblClickMessage& message) {
    DispatchMouseDown(0, true);
    return true;
}

// From src/GUI/0x00512990_GUI_ScaleformManager_HandleMessage_GUICursorRightButtonDownMessage.cpp
// FUNCTION: 0x00512990
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage(const ::GUICursorRightButtonDownMessage& message) {
    DispatchMouseDown(1, false);
    return true;
}

// From src/GUI/0x005129A0_GUI_ScaleformManager_HandleMessage_GUICursorRightButtonUpMessage.cpp
// FUNCTION: 0x005129A0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage(const ::GUICursorRightButtonUpMessage& message) {
    DispatchMouseUp(1);
    return true;
}

// From src/GUI/0x005129B0_GUI_ScaleformManager_HandleMessage_GUICursorRightButtonDblClickMessage.cpp
// FUNCTION: 0x005129B0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage(const ::GUICursorRightButtonDblClickMessage& message) {
    DispatchMouseDown(1, true);
    return true;
}

// From src/GUI/0x005129C0_GUI_ScaleformManager_HandleMessage_GUICursorMiddleButtonDownMessage.cpp
// FUNCTION: 0x005129C0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage(const ::GUICursorMiddleButtonDownMessage& message) {
    DispatchMouseDown(2, false);
    return true;
}

// From src/GUI/0x005129D0_GUI_ScaleformManager_HandleMessage_GUICursorMiddleButtonUpMessage.cpp
// FUNCTION: 0x005129D0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage(const ::GUICursorMiddleButtonUpMessage& message) {
    DispatchMouseUp(2);
    return true;
}

// From src/GUI/0x005129E0_GUI_ScaleformManager_HandleMessage_GUICursorMiddleButtonDblClickMessage.cpp
// FUNCTION: 0x005129E0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage(const ::GUICursorMiddleButtonDblClickMessage& message) {
    DispatchMouseDown(2, true);
    return true;
}

// From src/GUI/0x00514AF0_GUI_ScaleformManager_PreloadMovieDef.cpp
// FUNCTION: 0x00514AF0
void GUI::ScaleformManager::PreloadMovieDef(const ECBase::ECString& name) {
    GetMovieDef(name);
}

// From src/GUI/0x00514C70_GUI_ScaleformManager_HandleMessage_PlayMovieMessage.cpp
// FUNCTION: 0x00514C70
bool GUI::ScaleformManager::HandleMessage_PlayMovieMessage(const ::PlayMovieMessage& message) {
    OpenMovie(-1, message.movieName, -1, 0);
    return true;
}

// From src/GUI/0x005166C0_GUI_ScaleformManager_RegisterMessageHandlers.cpp
// FUNCTION: 0x005166C0
void GUI::ScaleformManager::RegisterMessageHandlers()
{
    GUI::ScaleformManager* self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_PlayMovieMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_StopMovieMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorScrollUpMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorScrollDownMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorLeftButtonDownMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorLeftButtonDblClickMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorLeftButtonUpMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorRightButtonDownMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorRightButtonDblClickMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorRightButtonUpMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorMiddleButtonDownMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorMiddleButtonDblClickMessage();
    self = (GUI::ScaleformManager*)MessageRegistry::Get();
    self->RegisterHandler_GUICursorMiddleButtonUpMessage();
}

// From src/GUI/0x00511940_GUI_ScaleformManager_StopMovie.cpp
// FUNCTION: 0x00511940
void GUI::ScaleformManager::StopMovie(const ECBase::ECString& name) {
    GuiMovie* movie = FindMovie(name);
    if (movie != 0) {
        int pos[2];
        MouseToViewport(pos);
        movie->SyncButtons(false, false, false, pos);
        movie->FinishSceneFromGame();
    }
}

// From src/GUI/0x005122A0_GUI_ScaleformManager_RegisterHandler_StopMovieMessage.cpp
// FUNCTION: 0x005122A0
void GUI::ScaleformManager::RegisterHandler_StopMovieMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<ScaleformManager,
        StopMovieMessage, &ScaleformManager::HandleMessage_StopMovieMessage> Handler;
    Handler* h = static_cast<Handler*>(::operator new(8));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        bool (ScaleformManager::*callback)(const StopMovieMessage&) =
            &ScaleformManager::HandleMessage_StopMovieMessage;
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&callback);
    } else {
        h = 0;
    }
    if ((StopMovieMessage::GetType::s_guard & 1) == 0) {
        StopMovieMessage::GetType::s_guard |= 1;
        StopMovieMessage::s_classInfo.parent = reinterpret_cast<::ClassInfo*>(&Messages::Message::s_classInfo);
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&StopMovieMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00517BF0_GUI_ScaleformManager_GetClassInfo.cpp
// FUNCTION: 0x00517BF0
Messages::ClassInfo* GUI::ScaleformManager::GetClassInfo() {
    if ((DAT_00C3139C & 1) == 0) {
        DAT_00C3139C = DAT_00C3139C | 1;
        DAT_00BF64F0 = (int)&DAT_00BF0440;
    }
    return &DAT_00BF64EC;
}
