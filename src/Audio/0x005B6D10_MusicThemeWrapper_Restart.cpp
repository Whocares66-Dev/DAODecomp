#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6D10
void MusicThemeWrapper::Restart()
{
    if (content != 0)
        content->Restart();
}
