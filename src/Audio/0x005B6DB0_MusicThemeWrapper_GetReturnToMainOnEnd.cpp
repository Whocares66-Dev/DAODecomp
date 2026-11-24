#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6DB0
bool MusicThemeWrapper::GetReturnToMainOnEnd()
{
    if (content != 0)
        return content->GetReturnToMainOnEnd();
    return false;
}
