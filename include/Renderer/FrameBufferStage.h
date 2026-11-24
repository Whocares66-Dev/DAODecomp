#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/FrameBufferFilter.h"

namespace Renderer {
// A stage of a frame-buffer effect: the filters that run for one event. 0x34 bytes (RTTI .?AVFrameBufferStage@Renderer@@,
// no base; constructor 0x00454470, destructor 0x00460390).
class FrameBufferStage {
public:
    virtual ~FrameBufferStage();                                           // 0x00460390
    FrameBufferStage(const ECBase::ECString& name, int event);             // 0x00454470
    void Refresh();                                                        // 0x0045F6E0
    void AddFilter(FrameBufferFilter* filter);                             // 0x00460400
    void Run(int event);                                                   // 0x0045FCD0: runs every filter when the event is this stage's
    void RunOwnEvent();                                                    // 0x0045FD40: Run(event)

    ECBase::ECString name;                                                 // +0x04
    int event;                                                             // +0x20
    bool filtersDirty;                                                     // +0x24
    ECBase::ECDynArray<FrameBufferFilter*> filters;                        // +0x28
};
}
