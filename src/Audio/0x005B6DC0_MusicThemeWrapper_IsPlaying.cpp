#include "EclipsePrivate/CMusicThemeContent.h"

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    bool IsPlaying(bool arg);
};

// FUNCTION: 0x005B6DC0
bool MusicThemeWrapper::IsPlaying(bool arg)
{
    if (this->content != 0)
    {
        return this->content->IsPlaying(arg);
    }
    return false;
}
