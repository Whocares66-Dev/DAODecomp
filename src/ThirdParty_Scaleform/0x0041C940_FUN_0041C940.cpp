#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "GFile.h"  // verified class header (tools/adopt.py)

// The stdio-backed file opened by the system file layer.
class GFILEFile : public GFile {
public:
    char* FileName;
    bool Opened;
    FILE* fd;
    UInt OpenFlags;
    SInt ErrorCode;
    SInt LastOp;

    GFILEFile(const char* path, UInt flags, UInt permissions) throw();
    virtual ~GFILEFile() throw();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual SInt Tell();
    virtual SInt64 LTell();
    virtual SInt GetLength();
    virtual SInt64 LGetLength();
    virtual SInt GetErrorCode();
    virtual SInt Write(const UByte*, SInt);
    virtual SInt Read(UByte*, SInt);
    virtual SInt SkipBytes(SInt);
    virtual SInt BytesAvailable();
    virtual bool Flush();
    virtual SInt Seek(SInt, SInt);
    virtual SInt64 LSeek(SInt64, SInt);
    virtual bool ChangeSize(SInt);
    virtual SInt CopyFromStream(GFile*, SInt);
    virtual bool Close();
};
int FUN_0041C590();
int FUN_008E2CD9(FILE**, const char*, const char*);

// Opens a file with flags and records its status.
// FUNCTION: 0x0041C940
GFILEFile::GFILEFile(const char* path, UInt flags, UInt permissions) throw()
{
    UInt len = strlen(path) + 1;
    FileName = (char*)GMemory::Alloc(len);
    memcpy(FileName, path, len);
    OpenFlags = flags;
    const char* mode = "rb";
    if (flags & Open_Truncate)
        mode = (flags & Open_Read) ? "w+b" : "wb";
    else if (flags & Open_Create)
        mode = (flags & Open_Read) ? "a+b" : "ab";
    else if (flags & Open_Write)
        mode = "r+b";
    int drive;
    volatile UINT oldMode[2];
    if (path && *path && path[1] == ':') {
        drive = 1;
        oldMode[1] = SetErrorMode(1);
    } else
        drive = 0;
    FUN_008E2CD9(&fd, FileName, mode);
    if (fd)
        rewind(fd);
    *(bool*)&Opened = fd != 0;
    if (!*(bool*)&Opened)
        ErrorCode = FUN_0041C590();
    else
        ErrorCode = 0;
    LastOp = 0;
    if (drive)
        SetErrorMode(oldMode[1]);
}
