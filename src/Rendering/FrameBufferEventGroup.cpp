#include "../../include/Renderer/FrameBufferEventGroup.h"

extern void _invalid_parameter_noinfo();

// From src/Rendering/0x0045FCD0_Renderer_FrameBufferEventGroup_Run.cpp
// FUNCTION: 0x0045FCD0
void Renderer::FrameBufferEventGroup::Run(int event)
{
    if (event == unk20) {
        FrameBufferFilter** begin = first;
        FrameBufferFilter** base;
        int n = begin == 0 ? 0 : last - begin;
        if (n != 0) {
            if (begin > last) {
                _invalid_parameter_noinfo();
            }
            if (begin >= last) {
                _invalid_parameter_noinfo();
            }
            base = begin;
        } else {
            base = 0;
        }
        int count = first == 0 ? 0 : last - first;
        for (unsigned i = 0; i < (unsigned)count; ++i) {
            base[i]->Execute();
        }
    }
}

// From src/Rendering/0x0045FD40_Renderer_FrameBufferEventGroup_RunOwnEvent.cpp
// FUNCTION: 0x0045FD40
void Renderer::FrameBufferEventGroup::RunOwnEvent()
{
    Run(unk20);
}
