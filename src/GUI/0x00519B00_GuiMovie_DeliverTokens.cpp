#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x00519B00
void GuiMovie::DeliverTokens(bool force)
{
    if (!force || (flags & 0x10)) {
        int batches = 0;
        unsigned start = 0;
        unsigned total;
        total = pendingTokenIds.size();
        _ReadWriteBarrier();
        while (total - start > 0) {
                unsigned count = total - start;
                ECBase::ECDynArray<const wchar_t*> names(count);
                for (unsigned i = start; i < total; ++i) {
                    names[i-start] = pendingTokenValues[i].c_str();
                }
                GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "TokenManager.BatchTokenReplacementCallbackIDs", 0, &pendingTokenIds[start], count, GFxMovie::SV_Sticky);
                GetMovieView()->SetVariableArray(GFxMovie::SA_StringW, "TokenManager.BatchTokenReplacementValues", 0, names.GetData(), names.size(), GFxMovie::SV_Sticky);
                Invoke("TokenManager.PerformBatchTokenReplacements", 0, 0, 0);
                ++batches;
                start = total;
                total = pendingTokenIds.size();
            if (batches > 10) break;
        }
        pendingTokenIds.Clear(false);
        pendingTokenValues.Clear(false);
    }
}
