#include "EclipsePrivate/CMusicThemeContent.h"  // verified class header (tools/adopt.py)

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    bool GetReturnToMainOnEnd();
};

// FUNCTION: 0x005B6DB0
bool MusicThemeWrapper::GetReturnToMainOnEnd()
{
    if (content != 0)
        return content->GetReturnToMainOnEnd();
    return false;
}
