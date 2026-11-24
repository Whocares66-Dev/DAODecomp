#include "gfx/GRefCount.h"
#include "../../include/GSysFile.h"


class GUnopenedFile : public GFile {
public:
    static __forceinline void* operator new(unsigned int size) throw() { void* p = GMemory::Alloc(size); if (p) { ((unsigned*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
    __forceinline GUnopenedFile() throw() {}
    virtual void Extra();
    virtual ~GUnopenedFile() throw(); virtual void GetFilePath(); virtual int IsValid(); virtual bool vf0C(); virtual int Tell(); virtual __int64 LTell(); virtual int GetLength(); virtual __int64 LGetLength(); virtual int GetErrorCode(); virtual int Write(const void*,int); virtual int Read(void*,int); virtual int SkipBytes(int); virtual int BytesAvailable(); virtual bool Flush(); virtual int Seek(int,int); virtual __int64 LSeek(__int64,int); virtual bool ChangeSize(int); virtual int CopyFromStream(GFile*,int); virtual bool Close();
};

class GBufferedFile : public GDelegatedFile { public:
    char padding[0x1c];
    static __forceinline void* operator new(unsigned int size) throw() { void* p = GMemory::Alloc(size); if (p) { ((unsigned*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
    GBufferedFile(GFile*) throw();
};

class GFILEFile : public GFile {};

GFILEFile* FUN_0041CA90(const char*, int, int);

__forceinline void ReleaseFile(GFile* file) { if (file) { typedef void (__fastcall *Release)(GFile*, int); Release release = (*(Release**)((char*)file + 8))[1]; release(file, 0); } }


#include <sys/types.h>
#include <sys/stat.h>

// From src/ThirdParty_Scaleform/0x0041B920_GSysFile_IsValid.cpp
// FUNCTION: 0x0041B920
int GSysFile::IsValid() {
    GFile* file = unk10;
    if (file && (unsigned char)file->IsValid()) return true;
    return false;
}

// From src/ThirdParty_Scaleform/0x0041BAA0_GSysFile_GSysFile.cpp
// FUNCTION: 0x0041BAA0
GSysFile::GSysFile() throw() {
    unk10 = *new GUnopenedFile;
}

// From src/ThirdParty_Scaleform/0x0041BB20_GSysFile_Open.cpp
// FUNCTION: 0x0041BB20
bool GSysFile::Open(const char* path, int mode, int flags) throw() {
    unk10 = *FUN_0041CA90(path, mode, flags);
    if (unk10 && (unsigned char)unk10->IsValid()) {
        if (mode & 0x20) unk10 = *new GBufferedFile(unk10.GetPtr());
        return true;
    }
    unk10 = *new GUnopenedFile;
    return false;
}

// From src/ThirdParty_Scaleform/0x0041BC10_GSysFile_GetErrorCode.cpp
// FUNCTION: 0x0041BC10
int GSysFile::GetErrorCode() {
    GFile* file = unk10;
    if (file) return file->GetErrorCode();
    return 0x1001;
}

// From src/ThirdParty_Scaleform/0x0041BC30_GSysFile_Close.cpp
// FUNCTION: 0x0041BC30
bool GSysFile::Close() {
    if ((unsigned char)IsValid()) {
        unk10->Close();
        unk10 = *new GUnopenedFile;
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0041BCE0_GSysFile_GSysFile.cpp
// FUNCTION: 0x0041BCE0
GSysFile::GSysFile(const char* path, int mode, int flags) {


    Open(path, mode, flags);
}

// From src/ThirdParty_Scaleform/0x0041C8E0_GSysFile_GetFileStat.cpp
// FUNCTION: 0x0041C8E0
bool GSysFile::GetFileStat(GFileStat* stat, const char* path) {
    struct __stat64 fileStat;
    if (_stat64(path, &fileStat) != 0) return false;
    stat->AccessTime = fileStat.st_atime;
    stat->ModifyTime = fileStat.st_mtime;
    stat->FileSize = fileStat.st_size;
    return true;
}
