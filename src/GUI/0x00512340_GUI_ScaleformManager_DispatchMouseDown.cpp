// Candidate for 0x00512340 GUI::ScaleformManager::DispatchMouseDown.

class GuiMovie;
#include "ECBase/ECDynArray.h"
// out of line in the exe
template<> bool ECBase::ECDynArray<GuiMovie*>::empty() const;
template<> GuiMovie*& ECBase::ECDynArray<GuiMovie*>::Back();

class GuiMovie {
public:
    void MouseDown(int button, int* pos, bool doubleClick);
};

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x15];
    bool running;
    char pad1[0x80 - 0x16];
    ECBase::ECDynArray<GuiMovie*> hoveredMovies;
    ECBase::ECDynArray<GuiMovie*> draggedMovies;
    GuiMovie* pressedMovie;
    static int* MouseToViewport(int* p);
    void DispatchMouseDown(int button, bool dblclick);
};
}

// FUNCTION: 0x00512340
void GUI::ScaleformManager::DispatchMouseDown(int button, bool dblclick) {
    if (!running) {
        return;
    }
    GuiMovie* hovered;
    if (hoveredMovies.empty()) {
        hovered = 0;
    } else {
        hovered = hoveredMovies.Back();
    }
    if (hovered == 0) {
        if (draggedMovies.empty() && pressedMovie == 0) {
            return;
        }
    }
    int pos[2];
    MouseToViewport(pos);
    if (pos[0] != -1 || pos[1] != -1) {
        if (hovered != 0) {
            hovered->MouseDown(button, pos, dblclick);
        }
        for (unsigned i = 0; i < draggedMovies.size(); ++i) {
            if ((*draggedMovies.GetOrDefault(i)) != hovered) {
                (*draggedMovies.GetOrDefault(i))->MouseDown(button, pos, dblclick);
            }
        }
        GuiMovie* pm = pressedMovie;
        if (pm != 0 && pm != hovered) {
            pm->MouseDown(button, pos, dblclick);
        }
        if (hovered != 0) {
            pressedMovie = hovered;
        }
    }
}
