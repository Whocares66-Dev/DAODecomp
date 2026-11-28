// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFile.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include <string.h>

// From src/ThirdParty_Scaleform/0x0041BD20_GBufferedFile_CopyFromStream.cpp
// The constructor emits these file delegation slots with the vftables.
// FUNCTION: 0x0041B910 GDelegatedFile::GetFilePath
// FUNCTION: 0x0041B940 GDelegatedFile::IsWritable
// FUNCTION: 0x0041B950 GDelegatedFile::Tell
// FUNCTION: 0x0041B960 GDelegatedFile::LTell
// FUNCTION: 0x0041B970 GDelegatedFile::GetLength
// FUNCTION: 0x0041B980 GDelegatedFile::GetErrorCode
// FUNCTION: 0x0041B990 GDelegatedFile::Write
// FUNCTION: 0x0041B9A0 GDelegatedFile::Read
// FUNCTION: 0x0041B9B0 GDelegatedFile::SkipBytes
// FUNCTION: 0x0041B9C0 GDelegatedFile::BytesAvailable
// FUNCTION: 0x0041B9D0 GDelegatedFile::Flush
// FUNCTION: 0x0041B9E0 GDelegatedFile::Seek
// FUNCTION: 0x0041B9F0 GDelegatedFile::LSeek
// FUNCTION: 0x0041BA10 GDelegatedFile::ChangeSize
// FUNCTION: 0x0041BA20 GDelegatedFile::CopyFromStream
// FUNCTION: 0x0041BA30 GDelegatedFile::Close
// FUNCTION: 0x0041BCB0 GDelegatedFile::`scalar deleting destructor'

// FUNCTION: 0x0041BD20
SInt GBufferedFile::CopyFromStream(GFile *stream, SInt count)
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

// From src/ThirdParty_Scaleform/0x0041BDD0_GBufferedFile_GBufferedFile.cpp
// FUNCTION: 0x0041BDD0
GBufferedFile::GBufferedFile() throw()
{
    void *p = GMemory::AllocAligned(0x1ff8, 0x20);
    BufferMode = NoBuffer;
    FilePos = 0;
    pBuffer = (UByte *)p;
}

// From src/ThirdParty_Scaleform/0x0041BE90_GBufferedFile_FlushBuffer.cpp
// FUNCTION: 0x0041BE20
GBufferedFile::GBufferedFile(GFile *pfile) throw() : GDelegatedFile(pfile)
{
    pBuffer = (UByte *)GMemory::AllocAligned(0x1ff8, 0x20, 0);
    BufferMode = NoBuffer;
    FilePos = pfile->LTell();
}

// FUNCTION: 0x0041BE90
void GBufferedFile::FlushBuffer()
{
    switch (BufferMode)
    {
    case ReadBuffer:
        if ((SInt)(DataSize - Pos) > 0)
            FilePos = pFile->LSeek((SInt)(Pos - DataSize), Seek_Cur);
        DataSize = 0;
        Pos = 0;
        break;
    case WriteBuffer:
        FilePos += pFile->Write(pBuffer, Pos);
        Pos = 0;
        break;
    }
}

// From src/ThirdParty_Scaleform/0x0041BF00_GBufferedFile_LoadBuffer.cpp
// FUNCTION: 0x0041BF00
void GBufferedFile::LoadBuffer()
{
    if (BufferMode == ReadBuffer)
    {
        SInt n = pFile->Read(pBuffer, 0x1ff8);
        Pos = 0;
        n &= (n < 0) - 1;
        FilePos += (UInt)n;
        DataSize = n;
    }
}

// From src/ThirdParty_Scaleform/0x0041BF40_GBufferedFile_Tell.cpp
// FUNCTION: 0x0041BF40
SInt GBufferedFile::Tell()
{
    if (BufferMode == ReadBuffer)
        return (SInt)FilePos - DataSize + Pos;
    SInt pos = pFile->Tell();
    if (pos != -1)
    {
        switch (BufferMode)
        {
        case ReadBuffer:
            pos += Pos - DataSize;
            break;
        case WriteBuffer:
            pos += Pos;
            break;
        }
    }
    return pos;
}

// From src/ThirdParty_Scaleform/0x0041BF80_GBufferedFile_LTell.cpp
// FUNCTION: 0x0041BF80
SInt64 GBufferedFile::LTell()
{
    if (BufferMode == ReadBuffer)
        return FilePos + ((UInt64)Pos - DataSize);
    SInt64 pos = pFile->LTell();
    if (pos != -1)
    {
        switch (BufferMode)
        {
        case ReadBuffer:
            pos -= (UInt)(DataSize - Pos);
            break;
        case WriteBuffer:
            pos += Pos;
            break;
        }
    }
    return pos;
}

// From src/ThirdParty_Scaleform/0x0041BFE0_GBufferedFile_GetLength.cpp
// FUNCTION: 0x0041BFE0
SInt GBufferedFile::GetLength()
{
    SInt length = pFile->GetLength();
    if (length != -1 && BufferMode == WriteBuffer)
    {
        SInt end = pFile->Tell() + Pos;
        if (end <= length)
            end = length;
        return end;
    }
    return length;
}

// From src/ThirdParty_Scaleform/0x0041C020_GBufferedFile_LGetLength.cpp
// FUNCTION: 0x0041C020
SInt64 GBufferedFile::LGetLength()
{
    SInt64 length = pFile->LGetLength();
    if (length != -1 && BufferMode == WriteBuffer)
    {
        SInt64 buffered = pFile->LTell() + Pos;
        if (buffered > length)
            length = buffered;
    }
    return length;
}

// From src/ThirdParty_Scaleform/0x0041C070_GBufferedFile_SkipBytes.cpp
// FUNCTION: 0x0041C070
SInt GBufferedFile::SkipBytes(SInt count)
{
    SInt skipped = 0;
    if (BufferMode == ReadBuffer)
    {
        skipped = DataSize - Pos;
        if (skipped >= count)
            skipped = count;
        Pos += skipped;
        count -= skipped;
    }
    if (count != 0)
    {
        SInt n = pFile->SkipBytes(count);
        if (n != -1)
        {
            skipped += n;
            FilePos += n;
        }
        else if (skipped <= 0)
        {
            return -1;
        }
    }
    return skipped;
}

// From src/ThirdParty_Scaleform/0x0041C0D0_GBufferedFile_BytesAvailable.cpp
// FUNCTION: 0x0041C0D0
SInt GBufferedFile::BytesAvailable()
{
    SInt n = pFile->BytesAvailable();
    switch (BufferMode)
    {
    case ReadBuffer:
        n += DataSize - Pos;
        break;
    case WriteBuffer:
        n -= Pos;
        if (n < 0)
            n = 0;
        break;
    }
    return n;
}

// From src/ThirdParty_Scaleform/0x0041C100_GBufferedFile_Flush.cpp
// FUNCTION: 0x0041C100
bool GBufferedFile::Flush()
{
    FlushBuffer();
    return pFile->Flush();
}

// From src/ThirdParty_Scaleform/0x0041C120_GBufferedFile_Seek.cpp
// FUNCTION: 0x0041C120
SInt GBufferedFile::Seek(SInt offset, SInt origin)
{
    if (origin == Seek_Cur)
    {
        UInt pos = Pos;
        if (pos + offset < DataSize)
        {
            Pos = pos + offset;
            return Pos + (UInt)FilePos - DataSize;
        }
    }
    else if (origin == Seek_Set)
    {
        if ((UInt64)(UInt)offset >= FilePos - DataSize && (UInt64)(UInt)offset < FilePos)
        {
            Pos = DataSize - (UInt)FilePos + offset;
            return Pos - DataSize + (UInt)FilePos;
        }
    }
    FlushBuffer();
    return (SInt)(FilePos = pFile->Seek(offset, origin));
}

// From src/ThirdParty_Scaleform/0x0041C1C0_GBufferedFile_LSeek.cpp
// FUNCTION: 0x0041C1C0
SInt64 GBufferedFile::LSeek(SInt64 offset, SInt origin)
{
    if (origin == Seek_Cur)
    {
        if (offset + Pos < DataSize)
        {
            Pos += (UInt)offset;
            return FilePos + Pos - DataSize;
        }
    }
    else if (origin == Seek_Set)
    {
        if (offset >= FilePos - DataSize && offset < FilePos)
        {
            Pos = DataSize + (UInt)offset - (UInt)FilePos;
            return FilePos + Pos - DataSize;
        }
    }
    FlushBuffer();
    return FilePos = pFile->LSeek(offset, origin);
}

// From src/ThirdParty_Scaleform/0x0041C2A0_GBufferedFile_ChangeSize.cpp
// FUNCTION: 0x0041C2A0
bool GBufferedFile::ChangeSize(SInt newSize)
{
    FlushBuffer();
    return pFile->ChangeSize(newSize);
}

// From src/ThirdParty_Scaleform/0x0041C2C0_GBufferedFile_Close.cpp
// FUNCTION: 0x0041C2C0
bool GBufferedFile::Close()
{
    switch (BufferMode)
    {
    case ReadBuffer:
        BufferMode = NoBuffer;
        break;
    case WriteBuffer:
        FlushBuffer();
        break;
    }
    return pFile->Close();
}

// FUNCTION: 0x0041C2F0
GBufferedFile::~GBufferedFile() throw()
{
    if (pFile)
        FlushBuffer();
    if (pBuffer)
        GFREE_ALIGN(pBuffer);
}

// From src/ThirdParty_Scaleform/0x0041C330_GBufferedFile_SetBufferMode.cpp
// FUNCTION: 0x0041C330
bool GBufferedFile::SetBufferMode(BufferModeType mode)
{
    if (!pBuffer)
        return false;
    if (mode != BufferMode)
        FlushBuffer();
    if (mode == WriteBuffer && (!pFile || !pFile->IsWritable()))
        return false;
    BufferMode = mode;
    Pos = 0;
    DataSize = 0;
    return true;
}

// From src/ThirdParty_Scaleform/0x0041C390_GBufferedFile_Write.cpp
// FUNCTION: 0x0041C390
SInt GBufferedFile::Write(const UByte *data, SInt count)
{
    if (BufferMode != WriteBuffer && !SetBufferMode(WriteBuffer))
    {
        SInt result = pFile->Write(data, count);
        if (result > 0)
            FilePos += result;
        return result;
    }
    if ((SInt)(0x1ff8 - Pos) < count)
    {
        FlushBuffer();
        if (count > 0x1000)
        {
            SInt result = pFile->Write(data, count);
            if (result > 0)
                FilePos += result;
            return result;
        }
    }
    memcpy(pBuffer + Pos, data, count);
    Pos += count;
    return count;
}

// From src/ThirdParty_Scaleform/0x0041C430_GBufferedFile_Read.cpp
// FUNCTION: 0x0041C430
SInt GBufferedFile::Read(UByte *data, SInt count)
{
    if (BufferMode != ReadBuffer && !SetBufferMode(ReadBuffer))
    {
        SInt bytesRead = pFile->Read(data, count);
        if (bytesRead > 0)
            FilePos += bytesRead;
        return bytesRead;
    }
    SInt available = DataSize - Pos;
    if (available >= count)
    {
        memcpy(data, pBuffer + Pos, count);
        Pos += count;
        return count;
    }
    memcpy(data, pBuffer + Pos, available);
    count -= available;
    data += available;
    Pos = DataSize;
    if (count > 0x1000)
    {
        SInt bytesRead = pFile->Read(data, count);
        if (bytesRead > 0)
        {
            FilePos += bytesRead;
            DataSize = 0;
            Pos = 0;
        }
        return available + (bytesRead == -1 ? 0 : bytesRead);
    }
    LoadBuffer();
    SInt refilled = DataSize - Pos;
    if (refilled < count)
        count = refilled;
    memcpy(data, pBuffer + Pos, count);
    Pos += count;
    return available + count;
}

// FUNCTION: 0x0041C530 GBufferedFile::`vector deleting destructor'

// FUNCTION: 0x0096BE00 GDelegatedFile::LGetLength
