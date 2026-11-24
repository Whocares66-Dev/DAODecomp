#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6DA0
void MusicThemeWrapper::Stop(int arg)
{
    if (content != 0)
        content->Stop(arg);
}
