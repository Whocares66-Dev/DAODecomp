#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6D20
bool MusicThemeWrapper::SetTheme(const ECBase::ECString& name, int delay)
{
    if (content != 0)
        return content->SetTheme(name, delay);
    return false;
}
