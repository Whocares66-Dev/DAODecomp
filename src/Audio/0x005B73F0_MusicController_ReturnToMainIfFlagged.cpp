// Candidate for 0x005B73F0 MusicController::ReturnToMainIfFlagged. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class MusicThemeWrapper {
public:
    bool GetReturnToMainOnEnd();
};

class MusicController {
public:
    int pad0[0x16];
    MusicThemeWrapper* theme;
    std::wstring returnTheme;
    bool SetTrack(void* track, bool flag, bool force);
    void ReturnToMainIfFlagged();
};

// FUNCTION: 0x005B73F0
void MusicController::ReturnToMainIfFlagged()
{
    if (this->theme != 0)
    {
        if (this->theme->GetReturnToMainOnEnd())
        {
            std::wstring track(L"main");
            this->SetTrack(&track, false, true);
        }
    }
}
