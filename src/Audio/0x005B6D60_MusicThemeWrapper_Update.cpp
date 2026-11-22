#include "EclipsePrivate/CMusicThemeContent.h"  // verified class header (tools/adopt.py)

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;
    void Update(float dt, int mode);
};

// FUNCTION: 0x005B6D60
void MusicThemeWrapper::Update(float dt, int mode)
{
    if (this->content != 0)
    {
        this->content->Update(dt, mode);
    }
}
