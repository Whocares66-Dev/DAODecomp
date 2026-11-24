#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

namespace EclipsePrivate {


class CContentRenderer_FMOD : public CContentRenderer {
public:
    virtual ~CContentRenderer_FMOD();
    bool StopEvent(FMOD::Event* event);
    static DWORD s_initThreadId;
};
}

// FUNCTION: 0x005BE650
bool EclipsePrivate::CContentRenderer_FMOD::StopEvent(FMOD::Event* event)
{
    if (event != 0) {
        if (GetCurrentThreadId() == s_initThreadId) {
            int fadeOutMs = 400;
            event->setPropertyByIndex(FMOD_EVENTPROPERTY_FADEOUT, &fadeOutMs, true);
            return event->stop() == FMOD_OK;
        }
    }
    return false;
}
