// Candidate for 0x005B6D40 MusicThemeWrapper::SetTrack. Check: python tools/daocheck.py <this file>

#include "EclipsePrivate/CMusicThemeContent.h"

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    bool SetTrack(std::wstring* track, bool flag, bool force);
};

// FUNCTION: 0x005B6D40
bool MusicThemeWrapper::SetTrack(std::wstring* track, bool flag, bool force)
{
    if (this->content != 0)
    {
        return this->content->SetTrack(track, flag, force);
    }
    return false;
}
