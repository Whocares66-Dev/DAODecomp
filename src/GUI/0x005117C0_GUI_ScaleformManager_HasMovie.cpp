// Candidate for 0x005117C0 GUI::ScaleformManager::HasMovie. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    static int __stdcall FindMovie(void* name);
    bool HasMovie(void* name);
};
}

// FUNCTION: 0x005117C0
bool GUI::ScaleformManager::HasMovie(void* name) {
    return FindMovie(name) != 0;
}
