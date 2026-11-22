#include "EclipsePrivate/CMusicThemeContent.h"  // verified class header (tools/adopt.py)
class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;

    bool SetMusicState(float state);
};

// FUNCTION: 0x005B6DF0
bool MusicThemeWrapper::SetMusicState(float state)
{
    if (content != 0)
    {
        return content->SetMusicState(state);
    }
    return false;
}
