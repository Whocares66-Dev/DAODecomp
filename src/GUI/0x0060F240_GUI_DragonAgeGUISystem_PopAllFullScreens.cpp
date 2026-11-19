namespace std {
    template<class T>
    class vector {
    public:
        bool empty() const;
    };
}

namespace GUI {
    class DragonAgeGUISystem {
    public:
        char pad0[0x1e4];
        std::vector<void*> fullScreens;
        void PopFullScreen();
        void PopAllFullScreens();
    };
}

// FUNCTION: 0x0060F240
void GUI::DragonAgeGUISystem::PopAllFullScreens()
{
    if (!fullScreens.empty()) {
        do {
            PopFullScreen();
        } while (!fullScreens.empty());
    }
}
