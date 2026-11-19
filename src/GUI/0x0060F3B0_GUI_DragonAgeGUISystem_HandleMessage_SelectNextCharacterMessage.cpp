// Candidate for 0x0060F3B0 GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
    class DragonAgeGUISystem {
    public:
        void SelectAdjacentCharacter(int direction);
        bool HandleMessage_SelectNextCharacterMessage(int message);
    };
}

// FUNCTION: 0x0060F3B0
bool GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage(int message)
{
    SelectAdjacentCharacter(1);
    return true;
}
