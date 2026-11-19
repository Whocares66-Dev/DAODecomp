namespace std {
template<class T> struct vector {
    int pad[4];
    void push_back(const T& v);
    int VectorIndexOf(const T* v);
};
}

class GuiMovie {
public:
    void SyncButtons(bool left, bool middle, bool right, int* pos);
};

class Input {
public:
    static Input* __cdecl Get();
    bool IsDown(int* key);
};

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x90];
    std::vector<unsigned int> draggedMovies;
    GuiMovie* pressedMovie;
    static void __cdecl MouseToViewport(int* out);
    void StartDragging(void* movie);
};
}

static __forceinline bool IsKeyDown(int k) {
    return Input::Get()->IsDown(&k);
}

// FUNCTION: 0x005159A0
void GUI::ScaleformManager::StartDragging(void* movie) {
    if (movie != 0) {
        int pos[2];
        MouseToViewport(pos);
        bool left = IsKeyDown(0x36);
        bool middle = IsKeyDown(0x37);
        bool right = IsKeyDown(0x38);
        if (pressedMovie != 0) {
            pressedMovie->SyncButtons(left, middle, right, pos);
        }
        if (draggedMovies.VectorIndexOf((unsigned int*)&movie) == -1) {
            draggedMovies.push_back(*(unsigned int*)&movie);
        }
    }
}
