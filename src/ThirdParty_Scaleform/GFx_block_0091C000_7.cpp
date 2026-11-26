// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxFileOpener.h"
#include "GFxLoader.h"
#include "GFxLog.h"
#include "gfx/GFxLoadProcess.h"
#include <wchar.h>
#include "GStd.h"

struct GFxLoaderState { char pad[0x10]; GFxFileOpener* opener; };
// GFxLoadVarsTask owns this context rather than the public GFxLoader facade.
class LoadStateContext {
public:
    char pad[0x10];
    GFxLoaderState* state;
    GPtr<GFxLog> log;
    GFile* FUN_0091DD20(const char*, unsigned);
};
// Opens a file through the installed opener, or logs its absence.

// From src/ThirdParty_Scaleform/0x0091DD20_FUN_0091DD20.cpp
// FUNCTION: 0x0091DD20
GFile* LoadStateContext::FUN_0091DD20(const char* filename, unsigned flags) {
    GFxFileOpener* opener = state->opener;
    if (!opener) {
        if (log && !(flags & 0x200000))
            log->LogError("Error: GFxLoader failed to open '%s', GFxFileOpener not installed\n", filename);
        return 0;
    }
    return opener->OpenFileEx(filename, (flags & 0x200000) ? GPtr<GFxLog>() : log);
}

// From src/ThirdParty_Scaleform/0x0091EAD0_GFxLoadProcess_AddDataResource.cpp
// FUNCTION: 0x0091EAD0
GFxResourceHandle GFxLoadProcess::AddDataResource(GFxResourceId rid, const GFxResourceData &resData)
{
    GFxResourceHandle rh = pLoadData->AddNewResourceHandle(rid);
    LoadTaskData* ploadData = pLoadData;
    GFxResourceDataNode* pnode = ploadData->AllocMovieDefClass<GFxResourceDataNode>();
    if (pnode)
    {
        pnode->Data = resData;
        pnode->BindIndex = rh.GetBindIndex();
        if (!pResourceData)
            pResourceData = pnode;
        if (ploadData->BindData.pResourceNodes)
            ploadData->BindData.pResourceNodesLast->pNext = pnode;
        else
            ploadData->BindData.pResourceNodes = pnode;
        ploadData->BindData.pResourceNodesLast = pnode;
        ResourceDataCount++;
    }
    return rh;
}

// From src/ThirdParty_Scaleform/0x0091F8A0_gfc_wcslen.cpp
// FUNCTION: 0x0091F8A0
UPInt gfc_wcslen(const wchar_t* text)
{
    return wcslen(text);
}
