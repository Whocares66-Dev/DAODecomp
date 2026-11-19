// Candidate for 0x005129F0 GUI::ScaleformManager::StopDragging. Check: python tools/daocheck.py <this file>

namespace Core {
struct Vector {
    template<class T> void VectorRemoveValue(T* value);
};
}

namespace GUI {
class ScaleformManager {
public:
    int pad0[0x24];
    Core::Vector draggedMovies;
    void StopDragging(void* movie);
};
}

// FUNCTION: 0x005129F0
void GUI::ScaleformManager::StopDragging(void* movie) {
    if (movie != 0) {
        draggedMovies.VectorRemoveValue(&movie);
    }
}
