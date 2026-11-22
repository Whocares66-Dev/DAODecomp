extern "C" void __cdecl _invalid_parameter_noinfo();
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

namespace std {
template <class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    vector(int);
    ~vector() { _Tidy(); }
    void _Tidy() throw();

    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T* GetAt(unsigned i) { if (i < size()) return &(*this)[i]; return &s_default; }

};
}


class Core {
public:
    template<class T> bool VectorContains(T* value);
    template<class T> void VectorClear(bool freeMemory);
};
namespace ECBase {
template<class T> class ECDynArray {
public:
    void* operator=(void* other);
};
}

struct Point;

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x80];
    std::vector<GuiMovie*> hoveredMovies;
    std::vector<GuiMovie*> draggedMovies;
    GuiMovie* pressedMovie;
    static int* MouseToViewport(int* p);
    void MoviesUnderPoint(const Point& point, std::vector<GuiMovie*>& out);
    void SendMouseMoves();
};
}

// FUNCTION: 0x00515680
void GUI::ScaleformManager::SendMouseMoves() {
    int pt[2];
    MouseToViewport(pt);
    if (pt[0] == -1 && pt[1] == -1) {
        for (unsigned i=0; i < hoveredMovies.size(); ++i) {
            (*hoveredMovies.GetAt(i))->SendMouseMove(pt, false);
        }
        ((Core*)&hoveredMovies)->VectorClear<GuiMovie*>(false);
        return;
    }
    std::vector<GuiMovie*> under(0);
    MoviesUnderPoint(*(const Point*)pt, under);
    for (unsigned i = 0; i < hoveredMovies.size(); i++) {
        if (!((Core*)&under)->VectorContains<GuiMovie*>(hoveredMovies.GetAt(i))) {
            (*hoveredMovies.GetAt(i))->SendMouseMove(pt, false);
        }
    }
    ((ECBase::ECDynArray<GuiMovie*>*)&hoveredMovies)->operator=(&under);
    bool seen = false;
    for (unsigned n = hoveredMovies.size(); n > 0; --n) {
        (*hoveredMovies.GetAt(n-1))->SendMouseMove(pt, !seen);
        if ((*hoveredMovies.GetAt(n-1))->unk24 & 0x20) seen = true;
    }
    for (unsigned i = 0; i < draggedMovies.size(); i++) {
        (*draggedMovies.GetAt(i))->SendMouseMove(pt, true);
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

