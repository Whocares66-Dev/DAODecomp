#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6D40
bool MusicThemeWrapper::SetTrack(ECBase::ECString* track, bool flag, bool force)
{
    if (content != 0)
        return content->SetTrack(track, flag, force);
    return false;
}
