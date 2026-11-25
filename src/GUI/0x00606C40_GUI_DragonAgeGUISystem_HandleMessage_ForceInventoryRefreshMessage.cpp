#include "GUI/DragonAgeGUISystem.h"
namespace Messages {
bool Send(void* param_1, void* param_2);
}



// FUNCTION: 0x00606C40
bool GUI::DragonAgeGUISystem::HandleMessage_ForceInventoryRefreshMessage(const ::GUI::ForceInventoryRefreshMessage& message_)
{
    void* message = (void*)&message_;
    void* p = Scene(8);
    if (p != 0) {
        Messages::Send(message, p);
    }
    return true;
}
