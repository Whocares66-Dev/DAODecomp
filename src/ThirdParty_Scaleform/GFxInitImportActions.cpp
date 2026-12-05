// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxTagLoaders.h"

// FUNCTION: 0x00912F70 GFxLoadProcess::AllocMovieDefClass<GFxImportData>

// FUNCTION: 0x00912FD0
void GSTDCALL GFx_ImportLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GFxStream *pin = p->GetStream();
    char *psourceUrl = pin->ReadString();
    int count = pin->ReadU16();
    const char *pformat = (tagInfo.TagType != GFxTag_Import2) ? "  importAssets: SourceUrl = %s, count = %d\n"
                                                              : "  importAssets2: SourceUrl = %s, count = %d\n";
    p->LogParse(pformat, psourceUrl, count);
    if (tagInfo.TagType == GFxTag_Import2)
        p->ReadU16();

    GFxImportData *pimport = p->AllocMovieDefClass<GFxImportData>();
    pimport->Frame = p->GetLoadingFrame();
    pimport->SourceUrl = psourceUrl;

    for (int i = 0; i < count; i++)
    {
        UInt16 id = pin->ReadU16();
        char *psymbolName = pin->ReadString();
        p->LogParse("  import: id = %d, name = %s\n", id, psymbolName);
        GFxResourceHandle hres = p->GetLoadTaskData()->AddNewResourceHandle(GFxResourceId(id));
        pimport->AddSymbol(psymbolName, id, hres.GetBindIndex());
        GFREE(psymbolName);
    }

    p->AddImportData(pimport);
    GFREE(psourceUrl);

    GFxInitImportActions *ptag = p->AllocTag<GFxInitImportActions>();
    ptag->SetImportIndex(pimport->ImportIndex);
    p->AddInitAction(GFxResourceId(), ptag);
}
