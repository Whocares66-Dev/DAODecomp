#pragma once
// The filter header supplies its own reconstructed support types.
#define std FrameBufferFilterStd
#define ECBase FrameBufferFilterECBase
#define Graphics FrameBufferFilterGraphics
#include "Renderer/FrameBufferFilter.h"
#undef Graphics
#undef ECBase
#undef std

namespace Renderer {
class FrameBufferEventGroup {
public:
    void Run(int event);
    void RunOwnEvent();
    char pad_0000[0x20];  // +0x0 unproven
    int unk20;  // +0x20 own, 2 files
    char pad_0024[0x8];  // +0x24 unproven
    FrameBufferFilter** first;  // +0x2C own, 1 files
    FrameBufferFilter** last;  // +0x30 own, 1 files
};
}
