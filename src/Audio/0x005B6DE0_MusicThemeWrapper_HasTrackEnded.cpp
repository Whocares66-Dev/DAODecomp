#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6DE0
bool MusicThemeWrapper::HasTrackEnded()
{
    if (content != 0)
        return content->HasTrackEnded();
    return false;
}
