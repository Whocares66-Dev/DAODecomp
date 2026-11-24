#include "Renderer/FrameBufferStage.h"

// From src/Rendering/0x00454470_Renderer_FrameBufferStage_FrameBufferStage.cpp
// FUNCTION: 0x00454470
Renderer::FrameBufferStage::FrameBufferStage(const ECBase::ECString& n, int e)
    : event(e), filtersDirty(false), filters(0)
{
    name = n;
}

// From src/Rendering/0x0045F6E0_Renderer_FrameBufferStage_Refresh.cpp

// FUNCTION: 0x0045F6E0
void Renderer::FrameBufferStage::Refresh() {
    for (unsigned int i = 0; i < filters.size(); ++i) {
        FrameBufferFilter* const* p = (i < filters.size()) ? filters.RawFirst() + i : &ECBase::ECDynArray<FrameBufferFilter*>::s_default;
        (*p)->Refresh();
    }
}

// From src/Rendering/0x00460390_Renderer_FrameBufferStage_FrameBufferStage.cpp
// FUNCTION: 0x00460390
Renderer::FrameBufferStage::~FrameBufferStage()
{
    filters.DeleteAll(true);
}

// From src/Rendering/0x00460400_Renderer_FrameBufferStage_AddFilter.cpp
// FUNCTION: 0x00460400
void Renderer::FrameBufferStage::AddFilter(FrameBufferFilter* filter)
{
    if (filter != 0 && filter->enabled) {
        filters.push_back(filter);
        filtersDirty = true;
    }
}
