// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxLoadXMLTask.h"
#include "gfx/GFxMovieDef.h"
#include "GFxURLBuilder.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0094F800
GFxLoadXMLTask::GFxLoadXMLTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url,
                               GFxLoadQueueEntry::XMLHolderType xmlHolder)
    : GFxTask(Id_MovieDataLoad), pLoadStates(pls), Level0Path(level0Path), Url(url), pXMLLoader(xmlHolder.Loader),
      Done(0)
{
}

// FUNCTION: 0x0094F9B0 GFxLoadXMLTask::~GFxLoadXMLTask
// FUNCTION: 0x0094FA20 GFxLoadXMLTask::`scalar deleting destructor'

// FUNCTION: 0x00952420
void GFxLoadXMLTask::Execute()
{
    GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadXML, Url, Level0Path);
    GFxString fileName;
    pLoadStates->BuildURL(&fileName, loc);
    static_cast<GFxXMLFileLoader *>(pXMLLoader.GetPtr())->Load(fileName.ToCStr(), pLoadStates->GetFileOpener());
    InterlockedExchange((volatile LONG *)&Done, 1);
}

// FUNCTION: 0x0094FA40
bool GFxLoadXMLTask::IsDone() const
{
    UInt32 done = Done;
    _ReadWriteBarrier();
    return done == 1;
}
