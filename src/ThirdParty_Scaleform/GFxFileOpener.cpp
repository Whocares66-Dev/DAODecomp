// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxFileOpener.h"
#include "GFile.h"
#include "GSysFile.h"
#include "GFxLog.h"

// FUNCTION: 0x0090CF40
GFile *GFxFileOpener::OpenFile(const char *purl)
{
    return new GSysFile(purl, GFile::Open_Read | GFile::Open_Buffered, GFile::Mode_ReadWrite);
}

// FUNCTION: 0x0090CF80
__int64 GFxFileOpener::GetFileModifyTime(const char *purl)
{
    GFileStat stat;
    if (GSysFile::GetFileStat(&stat, purl))
        return stat.ModifyTime;
    return -1;
}

// FUNCTION: 0x0090CFC0
GFile *GFxFileOpener::OpenFileEx(const char *purl, GFxLog *plog)
{
    GFile *pfile = OpenFile(purl);
    if (pfile && !pfile->GetErrorCode())
        return pfile;
    if (plog)
        plog->LogError("Error: GFxLoader failed to open '%s'\n", purl);
    if (pfile)
        pfile->Release();
    return 0;
}

// FUNCTION: 0x0090C4A0 GFxLogBase<GFxLog>::LogError
