#include "EclipsePrivate/CMusicThemeContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;

    void SetVolume(float volume);
};

// FUNCTION: 0x005B6D80
void MusicThemeWrapper::SetVolume(float volume)
{
    if (content != 0) {
        content->SetVolume(volume);
    }
}
