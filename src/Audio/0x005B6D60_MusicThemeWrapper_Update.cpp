#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6D60
void MusicThemeWrapper::Update(float dt, int mode)
{
    if (content != 0)
        content->Update(dt, mode);
}
