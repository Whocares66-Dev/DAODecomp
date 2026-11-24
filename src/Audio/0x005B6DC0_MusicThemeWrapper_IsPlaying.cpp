#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6DC0
bool MusicThemeWrapper::IsPlaying(bool needChannels)
{
    if (content != 0)
        return content->IsPlaying(needChannels);
    return false;
}
