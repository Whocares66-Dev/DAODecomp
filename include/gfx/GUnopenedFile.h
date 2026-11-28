#ifndef INC_GUNOPENEDFILE_H
#define INC_GUNOPENEDFILE_H

// GUnopenedFile: the file a GSysFile delegates to until Open succeeds
// (GSysFile::GSysFile and Open allocate it, 0x0041BAA0 / 0x0041BB20). RTTI base
// GFile, vftable 0x00AE0B04 (20 slots, all trivial stubs but the destructor).
// Size 0x10: GSysFile::Open's allocation before the vftable store is `push
// 0x10; call 0x00419220` (0x0041BABF). Slots (exe): 1 GetFilePath/4 Tell/6
// GetLength/12 BytesAvailable return 0 (0x004137B0), 2 IsValid/3 IsWritable/13
// Flush/ 18 Close/19 return false (0x005C5E80), 5 LTell/7 LGetLength 0x0041BA40
// (64-bit zero), 8 GetErrorCode 0x0041BA50, 9 Write/10 Read/14 Seek/17
// CopyFromStream 0x005230F0 (-1), 11 SkipBytes 0x009BD510, 15 LSeek 0x0041BA60,
// 16 ChangeSize 0x0091FC50.

#include "GFile.h"

class GUnopenedFile : public GFile
{
  public:
    GUnopenedFile()
    {
    }
    virtual ~GUnopenedFile()
    {
    } // slot 0, 0x0041BA70 (scalar deleting destructor)
    virtual const char *GetFilePath()
    {
        return 0;
    }
    virtual bool IsValid()
    {
        return false;
    }
    virtual bool IsWritable()
    {
        return false;
    }
    virtual SInt Tell()
    {
        return 0;
    }
    virtual SInt64 LTell()
    {
        return 0;
    }
    virtual SInt GetLength()
    {
        return 0;
    }
    virtual SInt64 LGetLength()
    {
        return 0;
    }
    virtual SInt GetErrorCode()
    {
        return Error_FileNotFound;
    }
    virtual SInt Write(const UByte *, SInt)
    {
        return -1;
    }
    virtual SInt Read(UByte *, SInt)
    {
        return -1;
    }
    virtual SInt SkipBytes(SInt)
    {
        return 0;
    }
    virtual SInt BytesAvailable()
    {
        return 0;
    }
    virtual bool Flush()
    {
        return false;
    }
    virtual SInt Seek(SInt, SInt)
    {
        return -1;
    }
    virtual SInt64 LSeek(SInt64, SInt)
    {
        return -1;
    }
    virtual bool ChangeSize(SInt)
    {
        return false;
    }
    virtual SInt CopyFromStream(GFile *, SInt)
    {
        return -1;
    }
    virtual bool Close()
    {
        return false;
    }
    // slot 19, 0x005C5E80 (ReturnFalse): GFile ends at slot 18
    // (GFile/GSysFile/GFILEFile vftables have 19 slots), but this class's table
    // has a 20th entry. The word after it (0x00AE0B54) is 0 and the locator
    // pointer follows at 0x00AE0B58.
    virtual bool vf19_005C5E80()
    {
        return false;
    }
};

#endif
