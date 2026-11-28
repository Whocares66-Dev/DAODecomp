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

// FUNCTION: 0x0045F6E0
void Renderer::FrameBufferStage::Refresh()
{
    for (unsigned int i = 0; i < filters.size(); ++i)
    {
        FrameBufferFilter *const *p =
            (i < filters.size()) ? filters.RawFirst() + i : &ECBase::ECDynArray<FrameBufferFilter *>::s_default;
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
void Renderer::FrameBufferStage::AddFilter(FrameBufferFilter *filter)
{
    if (filter != 0 && filter->enabled)
    {
        filters.push_back(filter);
        filtersDirty = true;
    }
}

// From src/Rendering/0x0045FCD0_Renderer_FrameBufferStage_Run.cpp
// FUNCTION: 0x0045FCD0
void Renderer::FrameBufferStage::Run(int ev)
{
    if (ev == event)
    {
        FrameBufferFilter **begin = filters.RawFirst();
        FrameBufferFilter **base;
        int n = begin == 0 ? 0 : filters.RawLast() - begin;
        if (n != 0)
        {
            if (begin > filters.RawLast())
            {
                _invalid_parameter_noinfo();
            }
            if (begin >= filters.RawLast())
            {
                _invalid_parameter_noinfo();
            }
            base = begin;
        }
        else
        {
            base = 0;
        }
        int count = filters.RawFirst() == 0 ? 0 : filters.RawLast() - filters.RawFirst();
        for (unsigned i = 0; i < (unsigned)count; ++i)
        {
            base[i]->Execute();
        }
    }
}

// From src/Rendering/0x0045FD40_Renderer_FrameBufferStage_RunOwnEvent.cpp
// FUNCTION: 0x0045FD40
void Renderer::FrameBufferStage::RunOwnEvent()
{
    Run(event);
}
