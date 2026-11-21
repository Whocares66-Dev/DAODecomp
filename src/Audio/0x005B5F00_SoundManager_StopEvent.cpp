#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    unsigned char StopEvent(void* event);
};

// FUNCTION: 0x005B5F00
unsigned char SoundManager::StopEvent(void* event)
{
    if (renderer != 0) {
        return renderer->StopEvent(event);
    }
    return 0;
}
