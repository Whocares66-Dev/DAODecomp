#pragma once
#include "GFile.h"
#include <stddef.h>
struct FileState
{
    virtual void vf00();
    virtual void vf04();
    virtual bool vf08() throw();
};
struct GFileConstantsData
{
    int pad[19];
    int value;
};
struct StreamState
{
    char pad[0x48];
    int unk48;
    int unk4C;
    StreamState *FUN_00916BE0(FileState *) throw();
    void FUN_00916F80(int);
    int read(void *, unsigned int);
};
struct GZState;
class AnimBase;
union Offset {
    int value;
    unsigned bits;
};

class GZLibFile : public GFile
{
  public:
    struct Stream
    {
        GFile *file;
        unsigned unk4;
        unsigned remaining;
    };
    virtual ~GZLibFile() throw();
    virtual const char *GetFilePath();
    virtual bool IsValid() throw();
    virtual bool IsWritable();
    virtual SInt Tell();
    virtual SInt64 LTell();
    virtual SInt GetLength();
    virtual SInt64 LGetLength();
    virtual SInt GetErrorCode();
    virtual SInt Write(const UByte *, SInt);
    virtual SInt Read(UByte *, SInt);
    virtual SInt SkipBytes(SInt);
    virtual SInt BytesAvailable();
    virtual bool Flush();
    virtual SInt Seek(SInt, SInt);
    virtual SInt64 LSeek(SInt64, SInt);
    virtual bool ChangeSize(SInt);
    virtual SInt CopyFromStream(GFile *, SInt);
    virtual bool Close();
    bool vfunction3();
    int vfunction5();
    int FUN_00916B10();
    void FUN_00916B60(int);
    int FUN_00916B80();
    GZLibFile(FileState *) throw();
    int FUN_00916DE0();
    int vfunction11(void *, unsigned int);
    int FUN_00917040(Offset, int);
    __forceinline int vfunction15(int x, int y)
    {
        return Seek(x, y);
    }
    __forceinline void vf38(int x, int y)
    {
        Seek(x, y);
    }
    union {
        StreamState *unk10;
        GFileConstantsData *GFileConstants;
        GZState *state;
        Stream *stream;
        int *words;
        AnimBase *animBase;
    };
};
