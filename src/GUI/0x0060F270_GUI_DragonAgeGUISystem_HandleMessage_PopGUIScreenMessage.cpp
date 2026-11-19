// Candidate for 0x0060F270 GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage.

namespace std {
    template<class T>
    class vector {
    public:
        bool empty();
    };
}

namespace GUI {
    class DragonAgeGUISystem {
    public:
        char pad0[0x1e4];
        std::vector<void*> fullScreens;
        void PopFullScreen();
        void FinishFullScreenGUIForMode();
        bool HandleMessage_PopGUIScreenMessage(void* message);
    };
}

// FUNCTION: 0x0060F270
bool GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage(void* message)
{
    PopFullScreen();
    if (fullScreens.empty()) {
        FinishFullScreenGUIForMode();
    }
    return false;
}
