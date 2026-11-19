// Candidate for 0x0060F3C0 GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
    class DragonAgeGUISystem {
    public:
        void SelectAdjacentCharacter(int direction);
        bool HandleMessage_SelectPreviousCharacterMessage(void* message);
    };
}

// FUNCTION: 0x0060F3C0
bool GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage(void* message)
{
    SelectAdjacentCharacter(-1);
    return true;
}
