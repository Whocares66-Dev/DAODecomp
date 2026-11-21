extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x00512480 GUI::ScaleformManager::DispatchMouseUp.

class GuiMovie {
public:
    bool IsHoldingButton() const;
    void MouseUp(int button, int* pos);
};

namespace std {
template<class T>
class vector {
public:
    void* unk0;
    T* first;
    T* last;
    void* unk3;
    bool empty();
    T* back();
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T* GetAt(unsigned i) { if (i < size()) return &(*this)[i]; return &s_default; }
};
}

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x15];
    bool running;
    char pad1[0x80 - 0x16];
    std::vector<GuiMovie*> hoveredMovies;
    std::vector<GuiMovie*> draggedMovies;
    GuiMovie* pressedMovie;
    void DispatchMouseUp(int button);
    static int* MouseToViewport(int* p);
};
}

// FUNCTION: 0x00512480
void GUI::ScaleformManager::DispatchMouseUp(int button) {
    if (!running) {
        return;
    }
    GuiMovie* hovered;
    if (hoveredMovies.empty()) {
        hovered = 0;
    } else {
        hovered = *hoveredMovies.back();
    }
    if (hovered == 0) {
        if (draggedMovies.empty() && pressedMovie == 0) {
            return;
        }
    }
    int pos[2];
    MouseToViewport(pos);
    if (pos[0] == -1 && pos[1] == -1) {
        return;
    }
    if (hovered != 0) {
        hovered->MouseUp(button, pos);
    }
    unsigned i = 0;
    while (i < draggedMovies.size()) {
        GuiMovie* m = (*draggedMovies.GetAt(i));
        if (m != hovered) {
            (*draggedMovies.GetAt(i))->MouseUp(button, pos);
        }
        i++;
    }
    GuiMovie* p = pressedMovie;
    if (p != 0) {
        if (p != hovered) {
            p->MouseUp(button, pos);
        }
        if (pressedMovie->IsHoldingButton()) {
            pressedMovie = 0;
        }
    }
}
