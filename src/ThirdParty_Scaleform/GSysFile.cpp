// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "../../include/GSysFile.h"

#include <sys/types.h>
#include <sys/stat.h>

// The file a GSysFile delegates to until Open succeeds.
class GUnopenedFile : public GFile {
public:
    __forceinline GUnopenedFile() throw() {}
    virtual ~GUnopenedFile() throw() {}
    virtual const char* GetFilePath() { return 0; }
    virtual bool IsValid() { return 0; }
    virtual bool IsWritable() { return 0; }
    virtual SInt Tell() { return 0; }
    virtual SInt64 LTell() { return 0; }
    virtual SInt GetLength() { return 0; }
    virtual SInt64 LGetLength() { return 0; }
    virtual SInt GetErrorCode() { return Error_FileNotFound; }
    virtual SInt Write(const UByte*, SInt) { return -1; }
    virtual SInt Read(UByte*, SInt) { return -1; }
    virtual SInt SkipBytes(SInt) { return 0; }
    virtual SInt BytesAvailable() { return 0; }
    virtual bool Flush() { return 0; }
    virtual SInt Seek(SInt, SInt) { return -1; }
    virtual SInt64 LSeek(SInt64, SInt) { return -1; }
    virtual bool ChangeSize(SInt) { return 0; }
    virtual SInt CopyFromStream(GFile*, SInt) { return -1; }
    virtual bool Close() { return 0; }
};

GFile* FUN_0041CA90(const char*, int, int);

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
bool GSysFile::Open(const char* path, SInt flags, SInt mode)
{
    pFile = *FUN_0041CA90(path, flags, mode);
    if (pFile && pFile->IsValid()) {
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
    GFile* file = pFile;
    if (file)
        return file->GetErrorCode();
    return Error_FileNotFound;
}

// FUNCTION: 0x0041BC30
bool GSysFile::Close()
{
    if (IsValid()) {
        pFile->Close();
        pFile = *new GUnopenedFile;
        return true;
    }
    return false;
}

// FUNCTION: 0x0041BCE0
GSysFile::GSysFile(const char* path, SInt flags, SInt mode)
{
    Open(path, flags, mode);
}

// FUNCTION: 0x0041C8E0
bool GSysFile::GetFileStat(GFileStat* stat, const char* path)
{
    struct __stat64 fileStat;
    if (_stat64(path, &fileStat) != 0)
        return false;
    stat->AccessTime = fileStat.st_atime;
    stat->ModifyTime = fileStat.st_mtime;
    stat->FileSize = fileStat.st_size;
    return true;
}
