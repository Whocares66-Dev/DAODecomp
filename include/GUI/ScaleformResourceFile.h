#pragma once
#include "GFile.h"
#include "ECBase/ECString.h"
#include "Resources.h"
#include "gfx/GRefCount.h"

namespace GUI {
class ScaleformResourceFile : public GFile {
public:
    static void* operator new(unsigned int size) {
        void* p = GMemory::Alloc(size);
        if (p != 0) {
            ((int*)p)[1] = 0x56471e89;
            ((int*)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    ScaleformResourceFile(int file);
    ScaleformResourceFile(const char* path);  // 0x00523220
    virtual ~ScaleformResourceFile() throw();  // 0x00522F50
    ECBase::ECString name;
    Resources res;
    const unsigned char* begin;
    const unsigned char* cursor;
    static ECBase::PoolCharString s_path;
    virtual const char* GetFilePath();  // 0x00523460
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual SInt Tell();
    virtual SInt64 LTell();
    virtual SInt GetLength();
    virtual SInt64 LGetLength();
    virtual SInt GetErrorCode();
    virtual SInt Write(const UByte* pbuffer, SInt numBytes);
    virtual SInt Read(UByte* pbuffer, SInt numBytes);
    virtual SInt SkipBytes(SInt numBytes);
    virtual SInt BytesAvailable();
    virtual bool Flush();
    virtual SInt Seek(SInt offset, SInt origin = Seek_Set);
    virtual SInt64 LSeek(SInt64 offset, SInt origin = Seek_Set);
    virtual bool ChangeSize(SInt newSize);
    virtual SInt CopyFromStream(GFile* pstream, SInt byteSize);
    virtual bool Close();
};
}
