#pragma once
#include "GFile.h"
#include <stddef.h>
#include "ZStream.h"

struct StreamState
{
    GFile *file;
    ZStream zStream;
    int compressedStart;
    int inflatedPosition;
    bool ended;
    int inflateError;
    int readPosition;
    int historyWriteOffset;
    int historySize;
    unsigned char history[0x400];
    unsigned char buffer[0x1000];

    StreamState *FUN_00916BE0(GFile *);     // 0x00916BE0
    int FUN_00916CD0(unsigned char *, int); // 0x00916CD0
    int FUN_00916E00(unsigned char *, int); // 0x00916E00
    int FUN_00916F80(int);                  // 0x00916F80
    __forceinline int ReadChunks(int);
    __forceinline void RetainSmall(unsigned char *, int, int);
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

    StreamState *streamState;
};
typedef char GZLibFile_size[sizeof(GZLibFile) == 0x14 ? 1 : -1];
typedef char GZLibFile_StreamState_size[sizeof(StreamState) == 0x1458 ? 1 : -1];
