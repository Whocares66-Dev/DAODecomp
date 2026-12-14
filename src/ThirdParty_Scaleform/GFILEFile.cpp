// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <windows.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "gfx/GFILEFile.h"
#include "GSysFile.h"

// Maps the C runtime errno to a GFile error code.
// FUNCTION: 0x0041C590
int FUN_0041C590()
{
    if (errno == ENOENT)
        return GFile::Error_FileNotFound;
    if (errno == EACCES || errno == EPERM)
        return GFile::Error_Access;
    return errno == ENOSPC ? GFile::Error_DiskFull : GFile::Error_IOError;
}

// Returns whether the underlying stdio file was opened (GFile vftable slot 2).
// FUNCTION: 0x0041C5D0
bool GFILEFile::IsValid()
{
    return Opened;
}

// FUNCTION: 0x0041C5E0
bool GFILEFile::IsWritable()
{
    return IsValid() && (OpenFlags & Open_Write);
}

// FUNCTION: 0x0041C600
SInt GFILEFile::Tell()
{
    int pos = ftell(FileHandle);
    if (pos < 0)
    {
        ErrorCode = FUN_0041C590();
    }
    return pos;
}

// FUNCTION: 0x0041C630
SInt64 GFILEFile::LTell()
{
    int position = ftell(FileHandle);
    if (position < 0)
        ErrorCode = FUN_0041C590();
    return position;
}

// FUNCTION: 0x0041C660
SInt GFILEFile::GetLength()
{
    int pos = Tell();
    if (pos >= 0)
    {
        Seek(0, Seek_End);
        int end = Tell();
        Seek(pos, Seek_Set);
        return end;
    }
    return -1;
}

// FUNCTION: 0x0041C6B0
SInt GFILEFile::Write(const UByte *data, SInt size)
{
    if (LastOp != 0 && LastOp != 2)
        fflush(FileHandle);
    LastOp = 2;
    SInt written = fwrite(data, 1, size, FileHandle);
    if (written < size)
        ErrorCode = FUN_0041C590();
    return written;
}

// FUNCTION: 0x0041C710
SInt GFILEFile::Read(UByte *data, SInt size)
{
    if (LastOp != 0 && LastOp != 1)
        fflush(FileHandle);
    LastOp = 1;
    SInt read = fread(data, 1, size, FileHandle);
    if (read < size)
        ErrorCode = FUN_0041C590();
    return read;
}

// FUNCTION: 0x0041C770
SInt GFILEFile::SkipBytes(int offset)
{
    __int64 before = LTell();
    __int64 after = LSeek(offset, Seek_Cur);
    if (before != -1 && after != -1)
        return (int)after - (int)before;
    return -1;
}

// FUNCTION: 0x0041C7C0
SInt GFILEFile::BytesAvailable()
{
    __int64 pos = LTell();
    __int64 len = LGetLength();
    if (pos != -1 && len != -1)
    {
        ErrorCode = 0;
        return (int)len - (int)pos;
    }
    ErrorCode = FUN_0041C590();
    return 0;
}

// FUNCTION: 0x0041C810
bool GFILEFile::Flush()
{
    int result = fflush(FileHandle);
    return !result;
}

// FUNCTION: 0x0041C830
int GFILEFile::Seek(int offset, int origin)
{
    int whence = SEEK_SET;
    switch (origin)
    {
    case Seek_Cur:
        whence = SEEK_CUR;
        break;
    case Seek_End:
        whence = SEEK_END;
        break;
    case Seek_Set:
        whence = SEEK_SET;
    default:
        if (offset == Tell())
            return Tell();
        break;
    }
    if (fseek(FileHandle, offset, whence) != 0)
        return -1;
    return Tell();
}

// FUNCTION: 0x0041C8A0
bool GFILEFile::ChangeSize(SInt)
{
    ErrorCode = Error_IOError;
    return false;
}

// FUNCTION: 0x0041C8B0
bool GFILEFile::Close()
{
    if (fclose(FileHandle) != 0)
    {
        ErrorCode = FUN_0041C590();
        return false;
    }
    Opened = false;
    FileHandle = 0;
    ErrorCode = 0;
    return true;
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

// FUNCTION: 0x0041C940
GFILEFile::GFILEFile(const char *path, int flags, int permissions)
{
    UInt len = strlen(path) + 1;
    Name = (char *)GMemory::Alloc(len);
    memcpy(Name, path, len);
    OpenFlags = flags;
    const char *mode = "rb";
    if (flags & Open_Truncate)
        mode = (flags & Open_Read) ? "w+b" : "wb";
    else if (flags & Open_Create)
        mode = (flags & Open_Read) ? "a+b" : "ab";
    else if (flags & Open_Write)
        mode = "r+b";
    int drive;
    UINT oldMode[2];
    if (path && *path && path[1] == ':')
    {
        drive = 1;
        oldMode[1] = SetErrorMode(1);
    }
    else
        drive = 0;
    fopen_s(&FileHandle, Name, mode);
    if (FileHandle)
        rewind(FileHandle);
    Opened = FileHandle != 0;
    if (!Opened)
        ErrorCode = FUN_0041C590();
    else
        ErrorCode = 0;
    LastOp = 0;
    if (drive)
        SetErrorMode(oldMode[1]);
}

// FUNCTION: 0x0041CA50 GFILEFile::`scalar deleting destructor'

// FUNCTION: 0x0041CA90
GFILEFile *FUN_0041CA90(const char *path, int flags, int permissions)
{
    return new GFILEFile(path, flags, permissions);
}

// Shared ICF stub (0x0041BD20, folded with GBufferedFile::CopyFromStream).
SInt GFILEFile::CopyFromStream(GFile *stream, SInt count)
{
    UByte buffer[0x4000];
    SInt total = 0;
    while (count)
    {
        SInt size = 1;
        if (count <= 0x4000)
            size = count;
        SInt read = stream->Read(buffer, size);
        SInt written = 0;
        if (read > 0)
            written = Write(buffer, read);
        total += written;
        count -= written;
        if (written < size)
            break;
    }
    return total;
}
