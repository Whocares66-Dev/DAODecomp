// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUnopenedFile.h"
#include "gfx/GFILEFile.h"
#include "../../include/GSysFile.h"

#include <sys/types.h>
#include <sys/stat.h>

// The file a GSysFile delegates to until Open succeeds.

GFILEFile *FUN_0041CA90(const char *, int, int);

// FUNCTION: 0x0041B920
bool GSysFile::IsValid()
{
    return pFile && pFile->IsValid();
}

// FUNCTION: 0x0041BAA0
GSysFile::GSysFile()
{
    pFile = *new GUnopenedFile;
}

// FUNCTION: 0x0041BB20
bool GSysFile::Open(const char *path, SInt flags, SInt mode)
{
    pFile = *FUN_0041CA90(path, flags, mode);
    if (pFile && pFile->IsValid())
    {
        if (flags & Open_NoFollow)
            pFile = *new GBufferedFile(pFile);
        return true;
    }
    pFile = *new GUnopenedFile;
    return false;
}

// FUNCTION: 0x0041BC10
SInt GSysFile::GetErrorCode()
{
    GFile *file = pFile;
    if (file)
        return file->GetErrorCode();
    return Error_FileNotFound;
}

// FUNCTION: 0x0041BC30
bool GSysFile::Close()
{
    if (IsValid())
    {
        pFile->Close();
        pFile = *new GUnopenedFile;
        return true;
    }
    return false;
}

// FUNCTION: 0x0041BCE0
GSysFile::GSysFile(const char *path, SInt flags, SInt mode)
{
    Open(path, flags, mode);
}

// FUNCTION: 0x0041C8E0
bool GSysFile::GetFileStat(GFileStat *stat, const char *path)
{
    struct __stat64 fileStat;
    if (_stat64(path, &fileStat) != 0)
        return false;
    stat->AccessTime = fileStat.st_atime;
    stat->ModifyTime = fileStat.st_mtime;
    stat->FileSize = fileStat.st_size;
    return true;
}
