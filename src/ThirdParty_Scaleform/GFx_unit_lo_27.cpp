// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

// Processes an XML load queue entry and dispatches the loaded data to its AS object.
// From src/ThirdParty_Scaleform/0x0094E2A0_FUN_0094E2A0.cpp
// FUNCTION: 0x0094E2A0
void GFxMovieRoot::ProcessLoadXML(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path)
{
    if (pentry->URL.GetLength())
    {
        GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_LoadXML, pentry->URL, level0Path);
        GFxString fileName;
        pls->BuildURL(&fileName, loc);
        static_cast<GFxASCSSFileLoader *>(pentry->XMLHolder.Loader.GetPtr())
            ->Load(fileName.ToCStr(), pls->GetFileOpener());
        GASEnvironment *penv = pLevel0Movie->GetASEnvironment();
        static_cast<GFxASCSSFileLoader *>(pentry->XMLHolder.Loader.GetPtr())
            ->Init(penv, pentry->XMLHolder.ASObj.ToObject(penv));
    }
}
