// Candidate for 0x00515680 GUI::ScaleformManager::SendMouseMoves.

class GuiMovie {
public:
    char pad0[0x24];
    unsigned char unk24;
    bool IsShown() const;
    void SendMouseMove(int* pos, bool dragging);
    void SyncButtons(bool left, bool middle, bool right, int* pos);
};

class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
};

__forceinline bool IsKeyDown(int key) { return Input::Get()->IsDown(&key); }

#include "ECBase/ECDynArray.h"

struct Point;

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x80];
    ECBase::ECDynArray<GuiMovie*> hoveredMovies;
    ECBase::ECDynArray<GuiMovie*> draggedMovies;
    GuiMovie* pressedMovie;
    static int* MouseToViewport(int* p);
    void MoviesUnderPoint(const Point& point, ECBase::ECDynArray<GuiMovie*>& out);
    void SendMouseMoves();
};
}

// FUNCTION: 0x00515680
void GUI::ScaleformManager::SendMouseMoves() {
    int pt[2];
    MouseToViewport(pt);
    if (pt[0] == -1 && pt[1] == -1) {
        for (unsigned i=0; i < hoveredMovies.size(); ++i) {
            (*hoveredMovies.GetOrDefault(i))->SendMouseMove(pt, false);
        }
        hoveredMovies.Clear(false);
        return;
    }
    ECBase::ECDynArray<GuiMovie*> under(0);
    MoviesUnderPoint(*(const Point*)pt, under);
    for (unsigned i = 0; i < hoveredMovies.size(); i++) {
        if (!under.VectorContains(*hoveredMovies.GetOrDefault(i))) {
            (*hoveredMovies.GetOrDefault(i))->SendMouseMove(pt, false);
        }
    }
    hoveredMovies = under;
    bool seen = false;
    for (unsigned n = hoveredMovies.size(); n > 0; --n) {
        (*hoveredMovies.GetOrDefault(n-1))->SendMouseMove(pt, !seen);
        if ((*hoveredMovies.GetOrDefault(n-1))->unk24 & 0x20) seen = true;
    }
    for (unsigned i = 0; i < draggedMovies.size(); i++) {
        (*draggedMovies.GetOrDefault(i))->SendMouseMove(pt, true);
    }
    if (pressedMovie && pressedMovie->IsShown()) {
        pressedMovie->SendMouseMove(pt, true);
        bool l = IsKeyDown(0x36);
        bool m = IsKeyDown(0x37);
        bool r = IsKeyDown(0x38);
        pressedMovie->SyncButtons(l, m, r, pt);
        if (!l && !m && !r) {
            pressedMovie = 0;
        }
    }
}

