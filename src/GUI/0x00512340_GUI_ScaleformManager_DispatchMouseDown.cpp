// Candidate for 0x00512340 GUI::ScaleformManager::DispatchMouseDown.

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk00;
    T* first;
    T* last;
    T* end;
    bool empty();
    T& back();
    unsigned size() {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo(); return first[i];
    }
    T* GetAt(unsigned i) { if (i < size()) return &(*this)[i]; return &s_default; }
    static T s_default;
};
}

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
    std::vector<GuiMovie*> hoveredMovies;
    std::vector<GuiMovie*> draggedMovies;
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
        hovered = hoveredMovies.back();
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
            if ((*draggedMovies.GetAt(i)) != hovered) {
                (*draggedMovies.GetAt(i))->MouseDown(button, pos, dblclick);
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
