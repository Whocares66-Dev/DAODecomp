#pragma once
#include "GFile.h"
#include <stddef.h>
#include "ZStream.h"
#include "gfx/GRefCount.h"

// The inflating reader behind GZLibFile: inflates from the wrapped file and keeps the last bytes output so short
// backward seeks need no re-inflating.
class GZLibFileImpl : public GNewOverrideBase
{
  public:
    enum
    {
        ZLib_BuffSize = 4096,
        ZLib_BacktrackSize = 1024
    };

    GPtr<GFile> pIn;       // +0x00
    ZStream Stream;        // +0x04
    SInt InitialStreamPos; // +0x3C position of the input stream where inflating started
    SInt LogicalStreamPos; // +0x40 stream position of the uncompressed data
    bool AtEofFlag;        // +0x44
    SInt ErrorCode;        // +0x48
    SInt UserPos;          // +0x4C user position, can be < LogicalStreamPos
    SInt BacktrackTail;    // +0x50 end of the data in the circular backtrack buffer
    SInt BacktrackSize;    // +0x54 usable bytes in the backtrack buffer
    UByte BacktrackBuffer[ZLib_BacktrackSize];
    UByte DataBuffer[ZLib_BuffSize];

    GZLibFileImpl(GFile *pin) throw();            // 0x00916BE0
    void Reset();                                 // 0x00916C70
    SInt InflateFromStream(void *dst, int bytes); // 0x00916CD0
    SInt Inflate(UByte *dst, int bytes);          // 0x00916E00
    SInt SetPosition(SInt offset);                // 0x00916F80

  private:
    __forceinline SInt InflateChunks(int bytes);
    __forceinline void SaveBacktrack(UByte *psrc, SInt bytesRead, SInt tailSpace);
};

class GZLibFile : public GFile
{
  public:
    virtual ~GZLibFile() throw();      // 0x00917150
    virtual const char *GetFilePath(); // 0x00916DE0
    virtual bool IsValid() throw();    // 0x00916AE0
    virtual bool IsWritable();
    virtual SInt Tell(); // 0x00916AF0
    virtual SInt64 LTell();
    virtual SInt GetLength(); // 0x00916B10
    virtual SInt64 LGetLength();
    virtual SInt GetErrorCode(); // 0x00916B50
    virtual SInt Write(const UByte *, SInt);
    virtual SInt Read(UByte *, SInt); // 0x00917020
    virtual SInt SkipBytes(SInt);     // 0x00916B60
    virtual SInt BytesAvailable();    // 0x00916B80
    virtual bool Flush();
    virtual SInt Seek(SInt, SInt); // 0x00917040
    virtual SInt64 LSeek(SInt64, SInt);
    virtual bool ChangeSize(SInt);
    virtual SInt CopyFromStream(GFile *, SInt);
    virtual bool Close();       // 0x009170D0
    GZLibFile(GFile *) throw(); // 0x00916D70

    GZLibFileImpl *pImpl;
};
typedef char GZLibFile_size[sizeof(GZLibFile) == 0x14 ? 1 : -1];
typedef char GZLibFileImpl_size[sizeof(GZLibFileImpl) == 0x1458 ? 1 : -1];
