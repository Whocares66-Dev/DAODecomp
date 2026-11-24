#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6D80
void MusicThemeWrapper::SetVolume(float volume)
{
    if (content != 0)
        content->SetVolume(volume);
}
