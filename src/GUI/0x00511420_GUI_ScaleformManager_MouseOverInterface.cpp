class GuiMovie;

namespace std {
template<class T>
class vector {
public:
    int data[4];
    bool empty();
};
}

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x15];
    bool running;
    char pad1[0x80 - 0x16];
    std::vector<GuiMovie*> hoveredMovies;
    char pad2[0xa0 - 0x90];
    GuiMovie* pressedMovie;
    bool MouseOverInterface();
};
}

// FUNCTION: 0x00511420
bool GUI::ScaleformManager::MouseOverInterface() {
    if (running) {
        return !hoveredMovies.empty() || pressedMovie != 0;
    }
    return false;
}
