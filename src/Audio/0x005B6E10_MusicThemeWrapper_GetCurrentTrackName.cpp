// Candidate for 0x005B6E10 MusicThemeWrapper::GetCurrentTrackName.

#include "EclipsePrivate/CMusicThemeContent.h"

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    bool GetCurrentTrackName(std::wstring* outName);
};

// FUNCTION: 0x005B6E10
bool MusicThemeWrapper::GetCurrentTrackName(std::wstring* outName)
{
    if (this->content != 0)
    {
        return this->content->GetCurrentTrackName(outName);
    }
    return false;
}
