#include "MusicController.h"
#include "MusicThemeWrapper.h"

// FUNCTION: 0x005BB510
bool MusicController::SetTheme(ECBase::ECString& name, bool oneShot)
{
    if (!initialised || musicDisabled || name.size() == 0) {
        StopTheme(0);
        return false;
    }
    if (theme == 0) {
        theme = new MusicThemeWrapper();
    } else if (name == themeName) {
        return true;
    }
    if (theme->SetTheme(name, 5)) {
        SetVolume(volume);
        themeName = name;
        oneShotTheme = oneShot;
        if (!oneShot) {
            returnTheme = name;
        }
    }
    lastMode = -1;
    return true;
}
