// Candidate for 0x00606C60 GUI::DragonAgeGUISystem::SetFollowerForGui. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
    class DragonAgeGUISystem {
    public:
        int pad0[0x1f4 / 4];
        unsigned int followerForGui;
        void SetFollowerForGui(int followerId);
    };
}

// FUNCTION: 0x00606C60
void GUI::DragonAgeGUISystem::SetFollowerForGui(int followerId)
{
    followerForGui = followerId;
}
