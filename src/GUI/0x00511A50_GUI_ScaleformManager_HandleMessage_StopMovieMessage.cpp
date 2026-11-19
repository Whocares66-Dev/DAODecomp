// Candidate for 0x00511A50 GUI::ScaleformManager::HandleMessage_StopMovieMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    static void __stdcall StopMovie(void* name);
    bool HandleMessage_StopMovieMessage(int message);
};
}

// FUNCTION: 0x00511A50
bool GUI::ScaleformManager::HandleMessage_StopMovieMessage(int message) {
    StopMovie((void*)(message + 4));
    return true;
}
