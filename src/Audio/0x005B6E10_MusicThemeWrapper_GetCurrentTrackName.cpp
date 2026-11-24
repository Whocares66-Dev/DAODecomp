#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6E10
bool MusicThemeWrapper::GetCurrentTrackName(ECBase::ECString* outName)
{
    if (content != 0)
        return content->GetCurrentTrackName(outName);
    return false;
}
