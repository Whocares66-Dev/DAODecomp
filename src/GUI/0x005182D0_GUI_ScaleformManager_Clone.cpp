// Candidate for 0x005182D0 GUI::ScaleformManager::Clone.

#include <vector>

class GuiMovie;

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x15];
    bool running;
    char pad1[0x80 - 0x16];
    std::vector<GuiMovie*> hoveredMovies;
    char pad2[0xa0 - 0x90];
    GuiMovie* pressedMovie;
    char pad3[0x204 - 0xa8];
    ScaleformManager(const ScaleformManager& other);
    virtual void* Clone();
    virtual void* GetClassInfo();
    virtual void* RegisterClass();
    virtual ~ScaleformManager();
};
}

// FUNCTION: 0x005182D0
void* GUI::ScaleformManager::Clone()
{
    return new ScaleformManager(*this);
}
