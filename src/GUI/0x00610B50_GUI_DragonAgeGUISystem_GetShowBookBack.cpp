// Candidate for 0x00610B50 GUI::DragonAgeGUISystem::GetShowBookBack. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Stub {
    struct GetByte_0xC_Holder {
        bool GetByte_0xC();
    };
}

namespace GUI {
    class DragonAgeGUISystem {
    public:
        int pad0[0x268 / 4];
        Stub::GetByte_0xC_Holder DragonAgeGUISystem_data;
        bool GetShowBookBack();
    };
}

// FUNCTION: 0x00610B50
bool GUI::DragonAgeGUISystem::GetShowBookBack()
{
    return DragonAgeGUISystem_data.GetByte_0xC();
}
