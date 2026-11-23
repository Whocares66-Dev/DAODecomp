#pragma strict_gs_check(on)
#include "Renderer/FrameBufferFilter.h"

namespace Renderer {
// FUNCTION: 0x0045D2F0
bool __cdecl BindTargetToFilter(void* filter, void* target, wchar_t* param)
{
    if (filter && target && ((char*)target)[0x28] && param && *(int*)((char*)target + 4) == 0) {
        ECBase::ECString s(param);
        FrameBufferFilter* f = (FrameBufferFilter*)filter;
        if (f->GetTextureParameter(&s) != 0) {
        } else {
            f->SetTextureParameter(&s, (char*)target + 0x58);
            return true;
        }
    }
    return false;
}
}


