namespace std {
    template<class T> struct vector {
        bool empty();
    };
}

namespace GUI {
    class DragonAgeGUISystem {
    public:
        char pad0[0x1e4];
        std::vector<void*> fullScreens;
        void PopFullScreen();
        void ShowAndPushScene(unsigned int sceneId);
        void ShowOnlyFullScreen(unsigned int sceneId);
    };
}

// FUNCTION: 0x00611740
void GUI::DragonAgeGUISystem::ShowOnlyFullScreen(unsigned int sceneId)
{
    while (!fullScreens.empty()) {
        PopFullScreen();
    }
    ShowAndPushScene(sceneId);
}
