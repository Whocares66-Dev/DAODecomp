#pragma once
#include "ECBase/ECDynArray.h"
#include "Renderer/FrameBufferFilter.h"

namespace Renderer {
// The address library's name for the Run and RunOwnEvent of FrameBufferStage's object (0x0045FCD0, 0x0045FD40): the
// stage objects (Renderer::FrameBufferStage, RTTI with no base) are what they are called on. This view has the stage's
// layout from its event on; the first 0x20 bytes are its vftable and name.
class FrameBufferEventGroup {
public:
    void Run(int event);       // 0x0045FCD0: runs every filter when the event is this one
    void RunOwnEvent();        // 0x0045FD40: Run(event)
    char pad_0000[0x20];       // +0x00 vftable, ECString name
    int own_event;             // +0x20 (0x0045FCD0 cmp [esi+0x20])
    bool filtersDirty;         // +0x24
    ECBase::ECDynArray<FrameBufferFilter*> filters;  // +0x28 (first +0x2C, last +0x30: 0x0045FCD0)
};
}
