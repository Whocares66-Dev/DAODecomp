#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
#include "SoundManager.h"
namespace EclipsePrivate {

}

// FUNCTION: 0x005B5F00
unsigned char SoundManager::StopEvent(void* event)
{
    if (renderer != 0) {
        return renderer->StopEvent(event);
    }
    return 0;
}
