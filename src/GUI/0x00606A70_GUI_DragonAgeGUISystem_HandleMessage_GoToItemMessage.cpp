#include "SetFullScreenGUIMessage.h"

namespace Messages {
    bool Send(void* param_1, void* param_2);
}

namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    bool HandleMessage_GoToItemMessage(void* message);
};
}

// FUNCTION: 0x00606A70
bool GUI::DragonAgeGUISystem::HandleMessage_GoToItemMessage(void* message)
{
    struct InventoryName {
        int storage[sizeof(ECBase::ECString) / sizeof(int)];
        __forceinline InventoryName() { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(L"Inventory"); }
        __forceinline ~InventoryName() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
        __forceinline operator const ECBase::ECString&() const { return *(const ECBase::ECString*)storage; }
    } name;
    {
        Messages::Send(&SetFullScreenGUIMessage(name), this);
    }
    return true;
}





