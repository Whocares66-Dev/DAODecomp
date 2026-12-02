// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxLoadXMLTask.h"
#include "gfx/GFxMovieDef.h"
#include "GFxURLBuilder.h"

// NONMATCHING: 30 bytes differ; the exe reloads the loader parameter after AddRef (ecx), this build keeps it in edi
// FUNCTION: 0x0094F800
GFxLoadXMLTask::GFxLoadXMLTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url, GASValue xmlObj,
                               GPtr<GFxXMLFileLoader> pxmlLoader)
    : GFxTask(Id_MovieDataLoad), pLoadStates(pls), Level0Path(level0Path), Url(url), pXMLLoader(pxmlLoader), Done(0)
{
    GUNUSED(xmlObj);
    // The task holds the only reference it needs; the parameter's goes now, before xmlObj's.
    pxmlLoader = 0;
}

// FUNCTION: 0x0094F9B0 GFxLoadXMLTask::~GFxLoadXMLTask
// FUNCTION: 0x0094FA20 GFxLoadXMLTask::`scalar deleting destructor'

// FUNCTION: 0x00952420
void GFxLoadXMLTask::Execute()
{
    GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadXML, Url, Level0Path);
    GFxString fileName;
    pLoadStates->BuildURL(&fileName, loc);
    pXMLLoader->Load(fileName.ToCStr(), pLoadStates->GetFileOpener());
    InterlockedExchange((volatile LONG *)&Done, 1);
}
