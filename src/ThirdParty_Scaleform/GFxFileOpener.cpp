// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxFileOpener.h"
#include "../../include/GFile.h"
#include "../../include/GSysFile.h"
#include "../../include/GFxLog.h"

// From src/ThirdParty_Scaleform/0x0090CF40_FUN_0090CF40.cpp
// FUNCTION: 0x0090CF40
GFile* GFxFileOpener::OpenFile(const char* purl) { return new GSysFile(purl, 0x21, 0x1b6); }

// From src/ThirdParty_Scaleform/0x0090CF80_FUN_0090CF80.cpp
// FUNCTION: 0x0090CF80
__int64 GFxFileOpener::GetFileModifyTime(const char* purl) {
    GFileStat stat;
    if (GSysFile::GetFileStat(&stat, purl)) return stat.ModifyTime;
    return -1;
}

// From src/ThirdParty_Scaleform/0x0090CFC0_FUN_0090CFC0.cpp
// FUNCTION: 0x0090CFC0
GFile* GFxFileOpener::OpenFileEx(const char* purl, GFxLog* plog)
{
    GFile* pfile = OpenFile(purl);
    if (pfile && !pfile->GetErrorCode())
        return pfile;
    if (plog)
        plog->LogError("Error: GFxLoader failed to open '%s'\n", purl);
    if (pfile)
        pfile->Release();
    return 0;
}
void GFxFileOpener_EmitRTTI() { GFxFileOpener obj; }
