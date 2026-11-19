namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class GuiMovie {
public:
    bool Invoke(const char* method, void* a, void* b, int c);
};

namespace GUI {
class ScaleformManager {
public:
    GuiMovie* FindMovie(const std::wstring& name);
};

class GUIWorldMap {
public:
    static bool PollTravelDone();
};
}

extern GUI::ScaleformManager* g_scaleformManager;

// FUNCTION: 0x0072EDC0
bool GUI::GUIWorldMap::PollTravelDone()
{
    char travelling = 0;
    volatile char fallback = 0;
    int buf[4];
    GuiMovie* movie;
    {
        std::wstring name(L"WorldMap");
        movie = g_scaleformManager->FindMovie(name);
    }
    if (movie != 0) {
        buf[0] = 0;
        if (movie->Invoke("WorldMap.GetTravelling", &buf[0], 0, 0)) {
            travelling = ((char*)buf)[8];
        }
        bool ok = movie->Invoke("WorldMap.GetAnimating", &buf[0], 0, 0);
        char animating = ok ? ((char*)buf)[8] : fallback;
        if (travelling != 0) {
            if (animating == 0) {
                movie->Invoke("WorldMap.AreaLoadedNotify", &buf[0], 0, 0);
            }
            return false;
        }
    }
    return true;
}
