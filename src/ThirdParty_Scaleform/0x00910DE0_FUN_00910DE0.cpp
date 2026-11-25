// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxTagLoaders.h"

// Reads the exported symbol names of a SWF export tag and registers them.
// FUNCTION: 0x00910DE0
void GSTDCALL GFx_ExportLoader(GFxLoadProcess* p, const GFxTagInfo& tagInfo)
{
    GUNUSED(tagInfo);

    UInt countVar = p->ReadU16();
    p->LogParse("  export: count = %d\n", countVar);

    for (UInt iVar = 0; iVar < countVar; iVar++)
    {
        UInt16 idVar = p->ReadU16();
        char* symbolNameVar = p->GetStream()->ReadString();
        p->LogParse("  export: id = %d, name = %s\n", idVar, symbolNameVar);

        GFxResourceId ridVar(idVar);
        GFxResourceHandle hresVar;
        if (p->GetResourceHandle(&hresVar, ridVar))
        {
            p->ExportResource(GFxString(symbolNameVar), ridVar, hresVar);
        }
        else
        {
            p->LogError("Export error: don't know how to export GFxResource '%s'\n", symbolNameVar);
        }
        GFREE(symbolNameVar);
    }
}
