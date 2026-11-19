// Candidate for 0x00514C70 GUI::ScaleformManager::HandleMessage_PlayMovieMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    static void __stdcall OpenMovie(int a, void* name, int b, int c);
    bool HandleMessage_PlayMovieMessage(int message);
};
}

// FUNCTION: 0x00514C70
bool GUI::ScaleformManager::HandleMessage_PlayMovieMessage(int message) {
    OpenMovie(-1, (void*)(message + 4), -1, 0);
    return true;
}
