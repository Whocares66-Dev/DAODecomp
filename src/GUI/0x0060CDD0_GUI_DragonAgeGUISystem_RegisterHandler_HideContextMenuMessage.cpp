// The registry header declares a legacy sender with the messaging namespace's name.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "HideContextMenuMessage.h"
#include "Messages/Private/MessageHandler.h"
// The shared receiver declarations contain only the callback overloads.
#define GUISystem GUISystemCallbacks
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef DragonAgeGUISystem
#undef GUISystem
Messages::ClassInfo Messages::GameMessage::s_classInfo;
Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo HideContextMenuMessage::s_classInfo;

extern unsigned int DAT_00C331FC; // HideContextMenuMessage::GetType::s_guard
extern unsigned int DAT_00C1D264; // Messages::GameMessage::GetType::s_guard

__forceinline void* GetHideContextMenuMessageType()
{
    if ((DAT_00C331FC & 1) == 0) {
        DAT_00C331FC = DAT_00C331FC | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideContextMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &HideContextMenuMessage::s_classInfo;
}

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class IBase1 {
public:
    virtual void vfA();
};
class IBase2 {
public:
    virtual void vfB();
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class GUISystem {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
ClassNode GUISystem::s_classInfo;

class DragonAgeGUISystem : public IBase1, public IBase2 {
public:
    bool HandleMessage(const ::HideContextMenuMessage& message);
    void RegisterHandler_HideContextMenuMessage();
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUISystem::GetClassInfo();
        }
        return &s_classInfo;
    }
};
ClassNode DragonAgeGUISystem::s_classInfo;
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    HideContextMenuMessage, &GUI::DragonAgeGUISystem::HandleMessage> HideContextMenuHandler;

template<>
inline HideContextMenuHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const HideContextMenuMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage;
}

// FUNCTION: 0x0060CDD0
void GUI::DragonAgeGUISystem::RegisterHandler_HideContextMenuMessage()
{
    HideContextMenuHandler* h = new HideContextMenuHandler;
    GetHideContextMenuMessageType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo, (unsigned int*)&HideContextMenuMessage::s_classInfo, (unsigned int)h);
}
