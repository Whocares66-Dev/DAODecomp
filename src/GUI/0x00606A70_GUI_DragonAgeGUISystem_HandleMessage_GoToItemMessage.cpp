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
        int storage[sizeof(std::wstring) / sizeof(int)];
        __forceinline InventoryName() { ((std::wstring*)storage)->std::wstring::wstring(L"Inventory"); }
        __forceinline ~InventoryName() { ((std::wstring*)storage)->std::wstring::~wstring(); }
        __forceinline operator const std::wstring&() const { return *(const std::wstring*)storage; }
    } name;
    {
        Messages::Send(&SetFullScreenGUIMessage(name), this);
    }
    return true;
}





