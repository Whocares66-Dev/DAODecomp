#pragma once
#include "GRefCountBase.h"

class GFileConstants {};

class GFile : public GRefCountBase<GFile>, public GFileConstants {
public:
    GFile() throw();
    virtual ~GFile() throw();
    virtual void GetFilePath() = 0;
    virtual int IsValid() = 0;
    virtual bool vf0C() = 0;
    virtual int Tell() = 0;
    virtual __int64 LTell() = 0;
    virtual int GetLength() = 0;
    virtual __int64 LGetLength() = 0;
    virtual int GetErrorCode() = 0;
    virtual int Write(const void*, int) = 0;
    virtual int Read(void*, int) = 0;
    virtual int SkipBytes(int) = 0;
    virtual int BytesAvailable() = 0;
    virtual bool Flush() = 0;
    virtual int Seek(int, int) = 0;
    virtual __int64 LSeek(__int64, int) = 0;
    virtual bool ChangeSize(int) = 0;
    virtual int CopyFromStream(GFile*, int) = 0;
    virtual bool Close() = 0;
};

// The owner source emits the constructor; callers use its verified inline body.
#ifndef GFILE_OUT_OF_LINE
__forceinline GFile::GFile() throw() { SetRefCountModeNoThrow(this, 1); }
#endif
