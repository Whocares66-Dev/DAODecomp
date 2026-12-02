// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "GFxURLBuilder.h"
#include "gfx/GFile.h"

// FUNCTION: 0x0094DF30
GFxLoadVarsTask::GFxLoadVarsTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url)
    : GFxTask(Id_MovieDataLoad), pLoadStates(pls), Level0Path(level0Path), Url(url), FileLen(0), Done(0),
      Succeeded(false)
{
}

// FUNCTION: 0x0094DFB0 GFxLoadVarsTask::~GFxLoadVarsTask
// FUNCTION: 0x0094F7A0 GFxLoadVarsTask::`scalar deleting destructor'

// FUNCTION: 0x00952330
void GFxLoadVarsTask::Execute()
{
    GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadVars, Url, Level0Path);
    GFxString fileName;
    pLoadStates->BuildURL(&fileName, loc);
    GPtr<GFile> pfile = *pLoadStates->OpenFile(fileName.ToCStr(), 0);
    if (pfile)
        Succeeded = GFx_ReadLoadVariables(pfile, &Data, &FileLen);
    else
        Succeeded = true;
    InterlockedExchange((volatile LONG *)&Done, 1);
}

// NONMATCHING: 15 bytes differ; the copy's argument loads and the two field copies use other scratch registers
// FUNCTION: 0x0094F7C0
bool GFxLoadVarsTask::GetData(GFxString *data, SInt *fileLen, bool *succeeded) const
{
    if (Done != 1)
        return false;
    *data = Data;
    *fileLen = FileLen;
    *succeeded = Succeeded;
    return true;
}
