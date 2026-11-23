// Candidate for 0x005B6D10 MusicThemeWrapper::Restart. Check: python tools/daocheck.py <this file>

#include "EclipsePrivate/CMusicThemeContent.h"

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    void Restart();
};

// FUNCTION: 0x005B6D10
void MusicThemeWrapper::Restart()
{
    if (this->content != 0)
    {
        this->content->Restart();
    }
}
