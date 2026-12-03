#include "Renderer/FrameBufferStage.h"

extern void _invalid_parameter_noinfo();

// From src/Rendering/0x00454470_Renderer_FrameBufferStage_FrameBufferStage.cpp
// FUNCTION: 0x00454470
Renderer::FrameBufferStage::FrameBufferStage(const ECBase::ECString &n, int e)
    : event(e), filtersDirty(false), filters(0)
{
    name = n;
}

// From src/Rendering/0x0045F6E0_Renderer_FrameBufferStage_Refresh.cpp
