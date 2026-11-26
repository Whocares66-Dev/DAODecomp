#include <wchar.h>
#include "ECBase/ECString.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FrameBufferResource.h"
#include "Renderer/FBIDumpRenderTarget.h"

namespace Renderer {

// FUNCTION: 0x00461190
bool __cdecl FBParseDump(FrameBufferFilter* filter, FrameBufferEffect* effect)
{
    wchar_t* tok = wcstok(0, L" \t");
    if (tok == 0) {
        return false;
    }
    ECBase::ECString name(tok);
    FrameBufferResource* target = effect->FindResource(&name);
    tok = wcstok(0, L" \t");
    ECBase::ECString path;
    if (tok == 0) {
        path = target->name + ".dds";
    } else {
        path.Assign(tok);
    }
    if (target->kind == 0) {
        FBIDumpRenderTarget* inst = new FBIDumpRenderTarget(target, &path);
        if (inst != 0) {
            if (inst->enabled != 0) {
                filter->AddInstruction(inst);
                return true;
            }
            delete inst;
        }
    }
    return false;
}

}
