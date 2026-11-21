#include "EclipsePrivate/CMusicThemeContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class MusicThemeWrapper {
public:
    EclipsePrivate::CMusicThemeContent* content;

    // FUNCTION: 0x005B6D20
    bool SetTheme(void* name, int delay);
};

bool MusicThemeWrapper::SetTheme(void* name, int delay) {
    if (content != 0) {
        return content->SetTheme(name, delay);
    }
    return false;
}
