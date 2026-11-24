#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6DF0
bool MusicThemeWrapper::SetMusicState(float state)
{
    if (content != 0)
        return content->SetMusicState(state);
    return false;
}
