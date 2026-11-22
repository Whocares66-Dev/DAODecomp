// Candidate for 0x005B6DA0 MusicThemeWrapper::Stop.

#include "EclipsePrivate/CMusicThemeContent.h"

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;  // +0x0
    void Stop(int arg);
};

// FUNCTION: 0x005B6DA0
void MusicThemeWrapper::Stop(int arg)
{
    if (content != 0) {
        content->Stop(arg);
    }
}
