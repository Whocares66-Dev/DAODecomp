// Candidate for 0x005B70C0 MusicController::PlayTrack.

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
    ~wstring();
};
}

class MusicThemeWrapper {
public:
    bool SetTrack(void* track, unsigned char flag, bool force);
};

struct TrackInfo {
    std::wstring name;
    unsigned char returnToMain;
    float delay;
};

class MusicController {
public:
    std::wstring seenTrack;
    std::wstring themeName;
    std::wstring returnTheme;
    int lastMode;
    MusicThemeWrapper* theme;
    std::wstring pendingTrack;
    unsigned char pendingReturnToMain;
    float pendingTrackDelay;

    bool PlayTrack(void* trackInfo);
};

// FUNCTION: 0x005B70C0
bool MusicController::PlayTrack(void* trackInfo)
{
    TrackInfo* info = (TrackInfo*)trackInfo;
    if (this->theme != 0) {
        if (info->delay <= 0.0f) {
            return this->theme->SetTrack(trackInfo, info->returnToMain, false);
        }
        this->pendingTrack = info->name;
        this->pendingTrackDelay = info->delay;
        this->pendingReturnToMain = info->returnToMain;
        return true;
    }
    return false;
}
