// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFile.h"
#include "gfx/GMemory.h"
#include <string.h>

static const UInt FileBufferSize = 0x1ff8;
static const SInt DirectIOThreshold = 0x1000;

static inline UByte *AllocateFileBuffer()
{
    return static_cast<UByte *>(GALLOC_ALIGN(FileBufferSize, 0x20));
}

// From src/ThirdParty_Scaleform/0x0041BD20_GBufferedFile_CopyFromStream.cpp
// FUNCTION: 0x0041BD20
SInt GBufferedFile::CopyFromStream(GFile *stream, SInt count)
{
    const SInt blockSize = 0x4000;
    UByte buffer[blockSize];
    SInt total = 0;
    while (count)
    {
        // The original requests one byte until the remaining count fits in the buffer.
        SInt size = 1;
        if (count <= blockSize)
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
GBufferedFile::GBufferedFile() throw() : pBuffer(AllocateFileBuffer()), BufferMode(NoBuffer), FilePos(0)
{
}

// FUNCTION: 0x0041BE20
GBufferedFile::GBufferedFile(GFile *pfile) throw()
    : GDelegatedFile(pfile), pBuffer(AllocateFileBuffer()), BufferMode(NoBuffer), FilePos(pfile->LTell())
{
}

// FUNCTION: 0x0041BE90
void GBufferedFile::FlushBuffer()
{
    switch (BufferMode)
    {
    case ReadBuffer: {
        const SInt unread = DataSize - Pos;
        if (unread > 0)
            FilePos = pFile->LSeek(static_cast<SInt>(Pos - DataSize), Seek_Cur);
        DataSize = 0;
        Pos = 0;
        break;
    }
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
        const SInt bytesRead = pFile->Read(pBuffer, FileBufferSize);
        Pos = 0;
        DataSize = bytesRead < 0 ? 0 : bytesRead;
        FilePos += DataSize;
    }
}

static inline UInt64 BufferedPosition(UInt64 end, UInt size, UInt pos)
{
    return end - size + pos;
}

// From src/ThirdParty_Scaleform/0x0041BF40_GBufferedFile_Tell.cpp
// FUNCTION: 0x0041BF40
SInt GBufferedFile::Tell()
{
    if (BufferMode == ReadBuffer)
        return static_cast<SInt>(BufferedPosition(FilePos, DataSize, Pos));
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
        return BufferedPosition(FilePos, DataSize, Pos);
    SInt64 pos = pFile->LTell();
    if (pos != -1)
    {
        switch (BufferMode)
        {
        case ReadBuffer:
            pos -= DataSize - Pos;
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
        const UInt pos = Pos;
        if (pos + offset < DataSize)
        {
            Pos = pos + offset;
            return static_cast<SInt>(BufferedPosition(FilePos, DataSize, Pos));
        }
    }
    else if (origin == Seek_Set)
    {
        // The 32-bit offset is zero-extended for the range test.
        const UInt target = offset;
        const UInt64 start = FilePos - DataSize;
        const UInt64 end = FilePos;
        if (target >= start && target < end)
        {
            Pos = DataSize - static_cast<UInt>(FilePos) + target;
            return static_cast<SInt>(BufferedPosition(FilePos, DataSize, Pos));
        }
    }
    FlushBuffer();
    FilePos = pFile->Seek(offset, origin);
    return static_cast<SInt>(FilePos);
}

// From src/ThirdParty_Scaleform/0x0041C1C0_GBufferedFile_LSeek.cpp
// FUNCTION: 0x0041C1C0
SInt64 GBufferedFile::LSeek(SInt64 offset, SInt origin)
{
    if (origin == Seek_Cur)
    {
        if (offset + Pos < DataSize)
        {
            Pos += static_cast<UInt>(offset);
            return BufferedPosition(FilePos, DataSize, Pos);
        }
    }
    else if (origin == Seek_Set)
    {
        if (offset >= FilePos - DataSize && offset < FilePos)
        {
            Pos = static_cast<UInt>(offset - (FilePos - DataSize));
            return BufferedPosition(FilePos, DataSize, Pos);
        }
    }
    FlushBuffer();
    FilePos = pFile->LSeek(offset, origin);
    return FilePos;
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

static inline SInt WriteDirect(GFile *file, const UByte *data, SInt count, SInt64 &filePos)
{
    const SInt written = file->Write(data, count);
    if (written > 0)
        filePos += written;
    return written;
}

// From src/ThirdParty_Scaleform/0x0041C390_GBufferedFile_Write.cpp
// FUNCTION: 0x0041C390
SInt GBufferedFile::Write(const UByte *data, SInt count)
{
    if (BufferMode != WriteBuffer && !SetBufferMode(WriteBuffer))
        return WriteDirect(pFile, data, count, FilePos);
    const SInt remaining = FileBufferSize - Pos;
    if (remaining < count)
    {
        FlushBuffer();
        if (count > DirectIOThreshold)
            return WriteDirect(pFile, data, count, FilePos);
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
    if (count > DirectIOThreshold)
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
