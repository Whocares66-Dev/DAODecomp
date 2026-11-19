// Candidate for 0x005B7110 MusicController::SetTrack. Check: python tools/daocheck.py <this file>

class MusicThemeWrapper {
public:
    bool SetTrack(void* track, bool flag, bool force);
};

class MusicController {
public:
    int pad0[0x16];
    MusicThemeWrapper* theme;
    bool SetTrack(void* track, bool flag, bool force);
};

// FUNCTION: 0x005B7110
bool MusicController::SetTrack(void* track, bool flag, bool force)
{
    if (this->theme != 0)
    {
        return this->theme->SetTrack(track, flag, force);
    }
    return false;
}
