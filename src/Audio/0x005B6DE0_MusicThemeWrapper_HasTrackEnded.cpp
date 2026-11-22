// Candidate for 0x005B6DE0 MusicThemeWrapper::HasTrackEnded.

#include "EclipsePrivate/CMusicThemeContent.h"  // verified class header (tools/adopt.py)
class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    bool HasTrackEnded();
};

// FUNCTION: 0x005B6DE0
bool MusicThemeWrapper::HasTrackEnded()
{
    if (content != 0)
        return content->HasTrackEnded();
    return false;
}
