#pragma once
#include "GFile.h"
#include "ECBase/ECString.h"
#include "Resources.h"
#include "gfx/GRefCount.h"

namespace GUI
{
class ScaleformResourceFile : public GFile
{
  public:
    static void *operator new(unsigned int size)
    {
        void *p = GMemory::Alloc(size);
        if (p != 0)
        {
            ((int *)p)[1] = 0x56471e89;
            ((int *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    ScaleformResourceFile(int file);
    ScaleformResourceFile(const char *path); // 0x00523220
    virtual ~ScaleformResourceFile();        // 0x00522F50
    ECBase::ECString name;
    Resources res;
    const unsigned char *begin;
    const unsigned char *cursor;
    static ECBase::PoolCharString s_path;
    virtual const char *GetFilePath(); // 0x00523460
    virtual bool IsValid();            // 0x00522FC0
    virtual bool IsWritable();
    virtual int Tell(); // 0x00522FD0
    virtual SInt64 LTell();
    virtual int GetLength();      // 0x00523140
    virtual __int64 LGetLength(); // 0x00522FE0
    virtual int GetErrorCode();   // 0x00523150
    virtual SInt Write(const UByte *pbuffer, SInt numBytes);
    virtual SInt Read(UByte *pbuffer, SInt numBytes);
    virtual SInt SkipBytes(SInt numBytes);
    virtual int BytesAvailable(); // 0x00523060
    virtual bool Flush();
    virtual int Seek(int offset, int origin = Seek_Set); // 0x00523080
    virtual SInt64 LSeek(SInt64 offset, SInt origin = Seek_Set);
    virtual bool ChangeSize(SInt newSize);
    virtual int CopyFromStream(GFile *pstream, int byteSize);                                           // 0x005230F0
    virtual bool Close();                                                                               // 0x00523100
    ECBase::ECString ReplaceExtension(const ECBase::ECString &path, const ECBase::ECString &ext) const; // 0x00523170
};
} // namespace GUI
