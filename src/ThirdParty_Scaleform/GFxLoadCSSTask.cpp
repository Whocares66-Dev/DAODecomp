// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxLoadCSSTask.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GASStyleSheetProto.h"
#include "GFxURLBuilder.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0094F900
GFxLoadCSSTask::GFxLoadCSSTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url,
                               GFxLoadQueueEntry::LoadHolder cssHolder)
    : GFxTask(Id_MovieDataLoad), pLoadStates(pls), Level0Path(level0Path), Url(url), pCSSLoader(cssHolder.Loader),
      Done(0)
{
}

// FUNCTION: 0x009524F0
void GFxLoadCSSTask::Execute()
{
    GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadCSS, Url, Level0Path);
    GFxString fileName;
    pLoadStates->BuildURL(&fileName, loc);
    static_cast<GFxASCSSFileLoader *>(pCSSLoader.GetPtr())->Load(fileName.ToCStr(), pLoadStates->GetFileOpener());
    InterlockedExchange((volatile LONG *)&Done, 1);
}

// Identical to GFxLoadXMLTask::IsDone; the linker folds the two into 0x0094FA40, annotated there.
bool GFxLoadCSSTask::IsDone() const
{
    UInt32 done = Done;
    _ReadWriteBarrier();
    return done == 1;
}
