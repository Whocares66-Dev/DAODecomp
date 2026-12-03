#include "GZLibFile.h"
#include <string.h>

extern "C" int __cdecl inflateInit_(ZStream *, const char *, int);
extern "C" int __cdecl inflateReset(ZStream *);
extern "C" int __cdecl inflate(ZStream *, int);
extern "C" int __cdecl inflateEnd(ZStream *);

// From src/ThirdParty_Scaleform/0x00916AE0_FUN_00916AE0.cpp
// FUNCTION: 0x00916AE0
bool GZLibFile::IsValid() throw()
{
    return pImpl != 0;
}

// From src/ThirdParty_Scaleform/0x00916AF0_FUN_00916AF0.cpp
// FUNCTION: 0x00916AF0
int GZLibFile::Tell()
{
    if (pImpl == 0)
        return -1;
    return pImpl->UserPos;
}

// FUNCTION: 0x00916B00
SInt64 GZLibFile::LTell()
{
    return Tell();
}

// FUNCTION: 0x00916BC0
SInt64 GZLibFile::LSeek(SInt64 offset, SInt origin)
{
    return Seek(SInt(offset), origin);
}

// From src/ThirdParty_Scaleform/0x00916B10_FUN_00916B10.cpp
// FUNCTION: 0x00916B10
int GZLibFile::GetLength()
{
    if (!pImpl)
        return 0;
    if (pImpl->ErrorCode)
        return 0;
    int pos = pImpl->UserPos;
    int result = Seek(0, Seek_End);
    Seek(pos, Seek_Set);
    return result;
}

// From src/ThirdParty_Scaleform/0x00916B50_FUN_00916B50.cpp
// FUNCTION: 0x00916B50
int GZLibFile::GetErrorCode()
{
    if (pImpl != 0)
    {
        return pImpl->ErrorCode;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00916B60_FUN_00916B60.cpp
// FUNCTION: 0x00916B60
SInt GZLibFile::SkipBytes(SInt value)
{
    return Seek(value, Seek_Cur);
}

// From src/ThirdParty_Scaleform/0x00916B80_FUN_00916B80.cpp
// FUNCTION: 0x00916B80
int GZLibFile::BytesAvailable()
{
    if (!pImpl)
        return 0;
    if (pImpl->ErrorCode)
        return 0;
    int pos = pImpl->UserPos;
    int end = Seek(0, Seek_End);
    Seek(pos, Seek_Set);
    return end - pos;
}

// FUNCTION: 0x00916BE0
GZLibFileImpl::GZLibFileImpl(GFile *pin) throw()
{
    pIn = pin;
    InitialStreamPos = pin->Tell();
    LogicalStreamPos = 0;
    AtEofFlag = 0;
    ErrorCode = 0;
    Stream.zalloc = 0;
    Stream.zfree = 0;
    Stream.opaque = 0;
    Stream.nextIn = 0;
    Stream.avail_in = 0;
    Stream.next_out = 0;
    Stream.avail_out = 0;
    if (inflateInit_(&Stream, "1.2.3", sizeof(ZStream)))
    {
        ErrorCode = 1;
        return;
    }
    BacktrackSize = 0;
    BacktrackTail = 0;
    UserPos = 0;
}

// Discards the inflated data and rewinds to the start (needed to seek backwards).
// FUNCTION: 0x00916C70
void GZLibFileImpl::Reset()
{
    ErrorCode = 0;
    AtEofFlag = false;
    if (inflateReset(&Stream))
    {
        ErrorCode = 1;
        return;
    }
    Stream.nextIn = 0;
    Stream.avail_in = 0;
    Stream.next_out = 0;
    Stream.avail_out = 0;
    pIn->Seek(InitialStreamPos, GFile::Seek_Set);
    LogicalStreamPos = 0;
    BacktrackSize = 0;
    BacktrackTail = 0;
    UserPos = 0;
}

__forceinline SInt GZLibFileImpl::InflateChunks(int bytes)
{
    for (;;)
    {
        if (!Stream.avail_in)
        {
            int n = pIn->Read(DataBuffer, sizeof(DataBuffer));
            if (!n)
                break;
            Stream.nextIn = DataBuffer;
            Stream.avail_in = n;
        }
        int result = inflate(&Stream, 2);
        if (result == 1)
        {
            int count = bytes - Stream.avail_out;
            LogicalStreamPos += count;
            AtEofFlag = true;
            return count;
        }
        if (result != 0)
        {
            ErrorCode = 1;
            break;
        }
        if (!Stream.avail_out)
            break;
    }
    int count = bytes - Stream.avail_out;
    LogicalStreamPos += count;
    return count;
}

// FUNCTION: 0x00916CD0
SInt GZLibFileImpl::InflateFromStream(void *dst, int bytes)
{
    if (ErrorCode)
        return 0;

    Stream.next_out = reinterpret_cast<int>(dst);
    Stream.avail_out = bytes;
    return InflateChunks(bytes);
}

__forceinline int Min(int a, int b)
{
    return a < b ? a : b;
}

__forceinline void GZLibFileImpl::SaveBacktrack(UByte *psrc, SInt bytesRead, SInt tailSpace)
{
    int first = Min(tailSpace, bytesRead);
    if (first > 0)
    {
        memcpy(BacktrackBuffer + static_cast<volatile int &>(BacktrackTail), psrc, first);
        psrc += first;
        BacktrackTail += first;
    }
    if (bytesRead > first)
    {
        BacktrackTail = bytesRead - first;
        memcpy(BacktrackBuffer, psrc, bytesRead - first);
    }
    if (BacktrackSize < ZLib_BacktrackSize)
    {
        BacktrackSize += bytesRead;
        if (BacktrackSize > ZLib_BacktrackSize)
            BacktrackSize = ZLib_BacktrackSize;
    }
}

// Reads what the backtrack buffer still holds, then inflates the rest and remembers its tail.
// FUNCTION: 0x00916E00
SInt GZLibFileImpl::Inflate(UByte *dst, int bytes)
{
    volatile int copied = 0;
    if (UserPos < LogicalStreamPos)
    {
        int available = LogicalStreamPos - UserPos;
        int remaining = available > bytes ? bytes : available;
        int fromBacktrack = remaining;
        if (available > BacktrackTail)
        {
            int start = BacktrackSize - available + BacktrackTail;
            int first = BacktrackSize - start;
            if (first > remaining)
                first = remaining;
            memcpy(dst, BacktrackBuffer + start, first);
            available -= first;
            remaining -= first;
            dst += first;
        }
        if (remaining > 0)
        {
            memcpy(dst, BacktrackBuffer + BacktrackTail - available, remaining);
            dst += remaining;
        }
        bytes -= fromBacktrack;
        UserPos += fromBacktrack;
        copied = fromBacktrack;
    }

    if (bytes > 0)
    {
        int bytesRead = InflateFromStream(dst, bytes);
        if (bytesRead >= ZLib_BacktrackSize)
        {
            BacktrackTail = ZLib_BacktrackSize;
            BacktrackSize = ZLib_BacktrackSize;
            memcpy(BacktrackBuffer, dst + (bytesRead - BacktrackSize), BacktrackSize);
        }
        else if (bytesRead > 0)
        {
            SaveBacktrack(dst, bytesRead, ZLib_BacktrackSize - BacktrackTail);
        }
        UserPos = LogicalStreamPos;
        return copied + bytesRead;
    }
    return copied;
}

// Seeks within the backtrack buffer, or re-reads (from the start when going back further).
// FUNCTION: 0x00916F80
SInt GZLibFileImpl::SetPosition(SInt offset)
{
    UByte temp[ZLib_BuffSize];
    int end = LogicalStreamPos;
    if (offset < end)
    {
        if (offset >= end - BacktrackSize)
        {
            UserPos = offset;
            return offset;
        }
        Reset();
    }
    else if (offset > end)
    {
        UserPos = end;
    }
    while (UserPos < offset)
    {
        int toRead = offset - UserPos;
        if (toRead >= ZLib_BuffSize)
            toRead = ZLib_BuffSize;
        if (!Inflate(temp, toRead))
            break;
    }
    return UserPos;
}

// From src/ThirdParty_Scaleform/0x00916D70_FUN_00916D70.cpp
// FUNCTION: 0x00916D70
GZLibFile::GZLibFile(GFile *f) throw() : pImpl(0)
{
    if (f && f->IsValid())
        pImpl = new GZLibFileImpl(f);
}

// From src/ThirdParty_Scaleform/0x00916DE0_FUN_00916DE0.cpp
// FUNCTION: 0x00916DE0
const char *GZLibFile::GetFilePath()
{
    GZLibFileImpl *s = pImpl;
    if (s)
        return s->pIn->GetFilePath();
    return 0;
}

// From src/ThirdParty_Scaleform/0x00917020_FUN_00917020.cpp
// FUNCTION: 0x00917020
SInt GZLibFile::Read(UByte *buffer, SInt size)
{
    if (pImpl == 0)
        return -1;
    return pImpl->Inflate(buffer, size);
}

// From src/ThirdParty_Scaleform/0x00917040_FUN_00917040.cpp
// FUNCTION: 0x00917040
SInt GZLibFile::Seek(SInt offsetArg, SInt origin)
{
    int &offset = offsetArg;
    if (!pImpl)
        return -1;
    if (pImpl->ErrorCode)
        return pImpl->UserPos;
    switch (origin)
    {
    case Seek_End:
        pImpl->SetPosition(0x7fffffff);
        if (!offset)
            break;
        offset += pImpl->UserPos;
        pImpl->SetPosition(offset);
        break;
    case Seek_Cur:
        offset += pImpl->UserPos;
    case Seek_Set:
        pImpl->SetPosition(offset);
        break;
    }
    return pImpl->UserPos;
}

// From src/ThirdParty_Scaleform/0x009170D0_FUN_009170D0.cpp
// FUNCTION: 0x009170D0
bool GZLibFile::Close()
{
    GZLibFileImpl *s = pImpl;
    if (!s)
        return false;
    if (static_cast<unsigned>(s->Stream.avail_in) > 0)
    {
        int pos = s->pIn->Tell();
        s->pIn->Seek(pos - s->Stream.avail_in, Seek_Set);
    }
    int result = inflateEnd(&pImpl->Stream);
    pImpl->pIn->Close();
    s = pImpl;
    if (s)
    {
        if (s->pIn)
            s->pIn->Release();
        GMemory::Free(s);
    }
    pImpl = 0;
    return result == 0;
}

// From src/ThirdParty_Scaleform/0x00917150_FUN_00917150.cpp
// FUNCTION: 0x00917150
GZLibFile::~GZLibFile() throw()
{
    GZLibFileImpl *s = pImpl;
    if (s)
    {
        if (static_cast<unsigned>(s->Stream.avail_in) > 0)
        {
            int pos = s->pIn->Tell();
            s->pIn->Seek(pos - s->Stream.avail_in, Seek_Set);
        }
        inflateEnd(&pImpl->Stream);
        s = pImpl;
        if (s)
        {
            if (s->pIn)
                s->pIn->Release();
            GMemory::Free(s);
        }
    }
}

SInt GZLibFile::Write(const UByte *, SInt)
{
    return 0;
}

SInt GZLibFile::CopyFromStream(GFile *, SInt)
{
    return 0;
}

// Shared ICF stubs (0x004137C0, 0x005C5E80, 0x0091FC50, 0x00522FE0).
bool GZLibFile::Flush()
{
    return true;
}

bool GZLibFile::IsWritable()
{
    return false;
}

bool GZLibFile::ChangeSize(SInt)
{
    return false;
}

SInt64 GZLibFile::LGetLength()
{
    return GetLength();
}
