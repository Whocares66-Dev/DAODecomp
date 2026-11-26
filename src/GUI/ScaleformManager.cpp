#include "GUI/ScaleformManager.h"
#include "StopMovieMessage.h"
#include "GFxMovieView.h"
#include "PlayMovieMessage.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "GUICursorScrollUpMessage.h"
#include "GUICursorScrollDownMessage.h"
#include "GUICursorLeftButtonDownMessage.h"
#include "GUICursorLeftButtonDblClickMessage.h"
#include "GUICursorLeftButtonUpMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h" // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h" // verified class header (tools/adopt.py)
#include "GUICursorRightButtonDblClickMessage.h" // verified class header (tools/adopt.py)
#include "GUICursorMiddleButtonDownMessage.h"
#include "GUICursorMiddleButtonUpMessage.h"
#include "Input.h"

struct ViewportRect {
    char pad0[0x24];
    bool enabled;
    int x28;
    int x2c;
    int x30;
    int x34;
};

class GraphicsDevice {
public:
    virtual void* unk00();
    virtual void* unk04();
    virtual void* unk08();
    virtual void* unk0C();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
    virtual void* unk1C();
    virtual void* unk20();
    virtual void* unk24();
    virtual void* unk28();
    virtual void* unk2C();
    virtual void* unk30();
    virtual void* unk34();
    virtual void* unk38();
    virtual void* unk3C();
    virtual void* unk40();
    virtual void* unk44();
    virtual void* unk48();
    virtual void* unk4C();
    virtual void* unk50();
    virtual void* unk54();
    virtual void* unk58();
    virtual void* unk5C();
    virtual void* unk60();
    virtual void* unk64();
    virtual void* unk68();
    virtual void* unk6C();
    virtual void* unk70();
    virtual void* unk74();
    virtual void* unk78();
    virtual void* unk7C();
    virtual void* unk80();
    virtual void* unk84();
    virtual void* unk88();
    virtual void* unk8C();
    virtual void* unk90();
    virtual void* unk94();
    virtual void* unk98();
    virtual void* unk9C();
    virtual void* unkA0();
    virtual void* unkA4();
    virtual void* unkA8();
    virtual void* unkAC();
    virtual void* unkB0();
    virtual void* unkB4();
    virtual void* unkB8();
    virtual void* unkBC();
    virtual void* unkC0();
    virtual void* unkC4();
    virtual ViewportRect* GetViewport();
};

extern GraphicsDevice* g_graphics;

extern int DAT_00C3139C;
extern int DAT_00BF64F0;
extern Messages::ClassInfo DAT_00BF64EC;
extern int DAT_00BF0440;

// GuiMovie has no header yet: the two members this calls.
class GuiMovie
{
public:
    void SyncButtons(bool left, bool middle, bool right, int* pos); // 0x00518BD0
    void FinishSceneFromGame(); // 0x00518CD0
};

// The shared header describes only the receiver's callback overloads.
using Messages::ClassInfo;

namespace GUI
{

}

ClassInfo StopMovieMessage::s_classInfo;
unsigned int StopMovieMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() { }

// From src/GUI/0x00510930_GUI_ScaleformManager_MapKeyCode.cpp

// FUNCTION: 0x00510930
int GUI::ScaleformManager::MapKeyCode(int key)
{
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
bool GUI::ScaleformManager::HasMovie(const ECBase::ECString& name)
{
    return FindMovie(name) != 0;
}

// From src/GUI/0x00511A50_GUI_ScaleformManager_HandleMessage_StopMovieMessage.cpp
// FUNCTION: 0x00511A50
bool GUI::ScaleformManager::HandleMessage_StopMovieMessage(const ::StopMovieMessage& message)
{
    StopMovie(message.text);
    return true;
}

// From src/GUI/0x00512960_GUI_ScaleformManager_HandleMessage_GUICursorLeftButtonDownMessage.cpp
// FUNCTION: 0x00512960
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage(
    const ::GUICursorLeftButtonDownMessage& message)
{
    DispatchMouseDown(0, false);
    return true;
}

// From src/GUI/0x00512970_GUI_ScaleformManager_HandleMessage_GUICursorLeftButtonUpMessage.cpp
// FUNCTION: 0x00512970
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage(const ::GUICursorLeftButtonUpMessage& message)
{
    DispatchMouseUp(0);
    return true;
}

// From src/GUI/0x00512980_GUI_ScaleformManager_HandleMessage_GUICursorLeftButtonDblClickMessage.cpp
// FUNCTION: 0x00512980
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage(
    const ::GUICursorLeftButtonDblClickMessage& message)
{
    DispatchMouseDown(0, true);
    return true;
}

// From src/GUI/0x00512990_GUI_ScaleformManager_HandleMessage_GUICursorRightButtonDownMessage.cpp
// FUNCTION: 0x00512990
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage(
    const ::GUICursorRightButtonDownMessage& message)
{
    DispatchMouseDown(1, false);
    return true;
}

// From src/GUI/0x005129A0_GUI_ScaleformManager_HandleMessage_GUICursorRightButtonUpMessage.cpp
// FUNCTION: 0x005129A0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage(const ::GUICursorRightButtonUpMessage& message)
{
    DispatchMouseUp(1);
    return true;
}

// From src/GUI/0x005129B0_GUI_ScaleformManager_HandleMessage_GUICursorRightButtonDblClickMessage.cpp
// FUNCTION: 0x005129B0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage(
    const ::GUICursorRightButtonDblClickMessage& message)
{
    DispatchMouseDown(1, true);
    return true;
}

// From src/GUI/0x005129C0_GUI_ScaleformManager_HandleMessage_GUICursorMiddleButtonDownMessage.cpp
// FUNCTION: 0x005129C0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage(
    const ::GUICursorMiddleButtonDownMessage& message)
{
    DispatchMouseDown(2, false);
    return true;
}

// From src/GUI/0x005129D0_GUI_ScaleformManager_HandleMessage_GUICursorMiddleButtonUpMessage.cpp
// FUNCTION: 0x005129D0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage(
    const ::GUICursorMiddleButtonUpMessage& message)
{
    DispatchMouseUp(2);
    return true;
}

// From src/GUI/0x005129E0_GUI_ScaleformManager_HandleMessage_GUICursorMiddleButtonDblClickMessage.cpp
// FUNCTION: 0x005129E0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage(
    const ::GUICursorMiddleButtonDblClickMessage& message)
{
    DispatchMouseDown(2, true);
    return true;
}

// From src/GUI/0x00514AF0_GUI_ScaleformManager_PreloadMovieDef.cpp
// FUNCTION: 0x00514AF0
void GUI::ScaleformManager::PreloadMovieDef(const ECBase::ECString& name)
{
    GetMovieDef(name);
}

// From src/GUI/0x00514C70_GUI_ScaleformManager_HandleMessage_PlayMovieMessage.cpp
// FUNCTION: 0x00514C70
bool GUI::ScaleformManager::HandleMessage_PlayMovieMessage(const ::PlayMovieMessage& message)
{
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
void GUI::ScaleformManager::StopMovie(const ECBase::ECString& name)
{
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
    typedef Messages::Private::MemberFunctionMessageHandler<ScaleformManager, StopMovieMessage,
        &ScaleformManager::HandleMessage_StopMovieMessage>
        Handler;
    Handler* h = static_cast<Handler*>(::operator new(8));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        bool (ScaleformManager::*callback)(const StopMovieMessage&) = &ScaleformManager::HandleMessage_StopMovieMessage;
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall**)(void*, void*)>(&callback);
    } else {
        h = 0;
    }
    if ((StopMovieMessage::GetType::s_guard & 1) == 0) {
        StopMovieMessage::GetType::s_guard |= 1;
        StopMovieMessage::s_classInfo.parent = reinterpret_cast< ::ClassInfo*>(&Messages::Message::s_classInfo);
    }
    reinterpret_cast<MessageRegistry*>(this)->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&StopMovieMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00517BF0_GUI_ScaleformManager_GetClassInfo.cpp
// FUNCTION: 0x00517BF0
Messages::ClassInfo* GUI::ScaleformManager::GetClassInfo()
{
    if ((DAT_00C3139C & 1) == 0) {
        DAT_00C3139C = DAT_00C3139C | 1;
        DAT_00BF64F0 = (int)&DAT_00BF0440;
    }
    return &DAT_00BF64EC;
}

// From src/GUI/0x00512840_GUI_ScaleformManager_RegisterHandler_GUICursorScrollUpMessage.cpp
// Keep this source's receiver layout alongside the template's overload list.

extern int DAT_00C3138C;
extern int DAT_00C1D264;

// FUNCTION: 0x00512840
void GUI::ScaleformManager::RegisterHandler_GUICursorScrollUpMessage()
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorScrollUpMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorScrollUpMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorScrollUpMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorScrollUpMessage>
        Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall**)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C3138C & 1) == 0) {
        DAT_00C3138C |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorScrollUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            reinterpret_cast<unsigned int*>(&GUICursorScrollUpMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x005128D0_GUI_ScaleformManager_RegisterHandler_GUICursorScrollDownMessage.cpp
// Keep this source's receiver layout alongside the template's overload list.

extern int DAT_00C31390;
extern int DAT_00C1D264;

// FUNCTION: 0x005128D0
void GUI::ScaleformManager::RegisterHandler_GUICursorScrollDownMessage()
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorScrollDownMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorScrollDownMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage>
        Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall**)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C31390 & 1) == 0) {
        DAT_00C31390 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorScrollDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            reinterpret_cast<unsigned int*>(&GUICursorScrollDownMessage::s_classInfo),
            reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00512E20_GUI_ScaleformManager_RegisterHandler_GUICursorLeftButtonDownMessage.cpp
// Keep this source's receiver layout alongside the template's overload list.

extern int DAT_00C31368;
extern int DAT_00C1D264;

// FUNCTION: 0x00512E20
void GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonDownMessage()
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorLeftButtonDownMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonDownMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage>
        Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall**)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C31368 & 1) == 0) {
        DAT_00C31368 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            reinterpret_cast<unsigned int*>(&GUICursorLeftButtonDownMessage::s_classInfo),
            reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00512EB0_GUI_ScaleformManager_RegisterHandler_GUICursorLeftButtonDblClickMessage.cpp
// Keep this source's receiver layout alongside the template's overload list.

extern int DAT_00c31370;
extern int DAT_00c1d264;

// FUNCTION: 0x00512EB0
void GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonDblClickMessage()
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorLeftButtonDblClickMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonDblClickMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage>
        Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall**)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00c31370 & 1) == 0) {
        DAT_00c31370 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            reinterpret_cast<unsigned int*>(&GUICursorLeftButtonDblClickMessage::s_classInfo),
            reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00512F40_GUI_ScaleformManager_RegisterHandler_GUICursorLeftButtonUpMessage.cpp
// This entry point supplements the minimal receiver declaration in the shared header.

typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorLeftButtonUpMessage,
    &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    union {
        bool (GUI::ScaleformManager::*method)(const GUICursorLeftButtonUpMessage&);
        bool(__thiscall* address)(void*, void*);
    } fn;
    fn.method = &GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage;
    scaleformHandlerFn = fn.address;
}

extern int DAT_00C1D264;

// FUNCTION: 0x00512F40
void GUI::ScaleformManager::RegisterHandler_GUICursorLeftButtonUpMessage()
{
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h = new (h) Handler();
    } else {
        h = 0;
    }
    if ((GUICursorLeftButtonUpMessage::GetType::s_guard & 1) == 0) {
        GUICursorLeftButtonUpMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorLeftButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&GUICursorLeftButtonUpMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00513060_GUI_ScaleformManager_RegisterHandler_GUICursorRightButtonDblClickMessage.cpp
extern int DAT_00c31388;
extern int DAT_00c1d264;
extern int DAT_00c3139c;

extern Messages::ClassInfo DAT_00BF64EC; // GUI::ScaleformManager::s_classInfo

// FUNCTION: 0x00513060
void __fastcall RegisterHandler_GUICursorRightButtonDblClickMessage(MessageRegistry* registry)
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorRightButtonDblClickMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage>
        Handler;
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorRightButtonDblClickMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *(bool(__thiscall**)(void*, void*)) & fp;
    } else {
        h = 0;
    }
    if ((DAT_00c31388 & 1) == 0) {
        DAT_00c31388 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorRightButtonDblClickMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c3139c & 1) == 0) {
        DAT_00c3139c |= 1;
        DAT_00BF64EC.parent = (Messages::ClassInfo*)&Messages::MessageReceiver::s_classInfo;
    }
    registry->Register((unsigned int*)&DAT_00BF64EC, (unsigned int*)&GUICursorRightButtonDblClickMessage::s_classInfo,
        (unsigned int)h);
}

// From src/GUI/0x00513180_GUI_ScaleformManager_RegisterHandler_GUICursorMiddleButtonDownMessage.cpp
// Keep this source's receiver layout alongside the template's overload list.

extern int DAT_00C31374;
extern int DAT_00C1D264;

// FUNCTION: 0x00513180
void GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonDownMessage()
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorMiddleButtonDownMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonDownMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage>
        Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall**)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C31374 & 1) == 0) {
        DAT_00C31374 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonDownMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            reinterpret_cast<unsigned int*>(&GUICursorMiddleButtonDownMessage::s_classInfo),
            reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x005132A0_GUI_ScaleformManager_RegisterHandler_GUICursorMiddleButtonUpMessage.cpp
// Keep this source's receiver layout alongside the template's overload list.

extern int DAT_00C31378;
extern int DAT_00C1D264;

// FUNCTION: 0x005132A0
void GUI::ScaleformManager::RegisterHandler_GUICursorMiddleButtonUpMessage()
{
    typedef bool (GUI::ScaleformManager::*HandlerFn)(const GUICursorMiddleButtonUpMessage&);
    HandlerFn fp = &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::ScaleformManager, GUICursorMiddleButtonUpMessage,
        &GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage>
        Handler;
    Handler* h = (Handler*)::operator new(8);
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall**)(void*, void*)>(&fp);
    } else {
        h = 0;
    }
    if ((DAT_00C31378 & 1) == 0) {
        DAT_00C31378 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUICursorMiddleButtonUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            reinterpret_cast<unsigned int*>(&GUICursorMiddleButtonUpMessage::s_classInfo),
            reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00515150_GUI_ScaleformManager_RegisterHandler_PlayMovieMessage.cpp
// The shared header describes only the receiver's callback overloads.

namespace GUI
{

}

Messages::ClassInfo PlayMovieMessage::s_classInfo;
unsigned int PlayMovieMessage::GetType::s_guard;

// FUNCTION: 0x00515150
void GUI::ScaleformManager::RegisterHandler_PlayMovieMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<ScaleformManager, PlayMovieMessage,
        &ScaleformManager::HandleMessage_PlayMovieMessage>
        Handler;
    Handler* h = static_cast<Handler*>(::operator new(8));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        bool (ScaleformManager::*callback)(const PlayMovieMessage&) = &ScaleformManager::HandleMessage_PlayMovieMessage;
        h->scaleformHandlerFn = *reinterpret_cast<bool(__thiscall**)(void*, void*)>(&callback);
    } else {
        h = 0;
    }
    if ((PlayMovieMessage::GetType::s_guard & 1) == 0) {
        PlayMovieMessage::GetType::s_guard |= 1;
        PlayMovieMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&PlayMovieMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00510850_GUI_ScaleformManager_MouseToViewport.cpp
// FUNCTION: 0x00510850
int* GUI::ScaleformManager::MouseToViewport(int* p) {
    int local = 0x2b;
    Input::Get()->AxisPair(p, &local);
    ViewportRect* r = g_graphics->GetViewport();
    if (r == 0 || !r->enabled) {
        return p;
    }
    if (p[0] >= r->x28 && p[1] <= r->x30 + r->x28 && p[1] >= r->x2c && p[1] <= r->x34 + r->x2c) {
        p[0] = p[0] - r->x28;
        p[1] = p[1] - r->x2c;
        return p;
    }
    p[1] = -1;
    p[0] = -1;
    return p;
}
