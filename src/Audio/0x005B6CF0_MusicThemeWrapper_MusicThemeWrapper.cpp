#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent.h"

// FUNCTION: 0x005B6CF0
MusicThemeWrapper::~MusicThemeWrapper()
{
    if (content != 0) {
        delete content;
        content = 0;
    }
}
