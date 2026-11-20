#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); GRefCountBaseImpl() throw(); bool SetRefCountMode(unsigned int) throw(); int pad04[3]; };
class GFile : public GRefCountBaseImpl {
public:
    __forceinline GFile() throw() { SetRefCountMode(1); }
    virtual void GetFilePath() = 0; virtual bool IsValid() = 0; virtual void vf0C() = 0; virtual int Tell() = 0; virtual __int64 LTell() = 0; virtual int GetLength() = 0; virtual __int64 LGetLength() = 0; virtual int GetErrorCode() = 0; virtual int Write(const void*,int) = 0; virtual int Read(void*,int) = 0; virtual int SkipBytes(int) = 0; virtual int BytesAvailable() = 0; virtual bool Flush() = 0; virtual bool Seek(int,int) = 0; virtual __int64 LSeek(__int64,int) = 0; virtual bool ChangeSize(int) = 0; virtual int CopyFromStream(GFile*,int) = 0; virtual bool Close() = 0;
};
class GDelegatedFile : public GFile { public: GFile* unk10; __forceinline GDelegatedFile() throw() { memset(&unk10, 0, sizeof(unk10)); } virtual ~GDelegatedFile() throw(); virtual void GetFilePath(); virtual bool IsValid(); virtual void vf0C(); virtual int Tell(); virtual __int64 LTell(); virtual int GetLength(); virtual __int64 LGetLength(); virtual int GetErrorCode(); virtual int Write(const void*,int); virtual int Read(void*,int); virtual int SkipBytes(int); virtual int BytesAvailable(); virtual bool Flush(); virtual bool Seek(int,int); virtual __int64 LSeek(__int64,int); virtual bool ChangeSize(int); virtual int CopyFromStream(GFile*,int); virtual bool Close(); };
class GUnopenedFile : public GFile {
public:
    static __forceinline void* operator new(unsigned int size) throw() { void* p = GMemory::Alloc(size); if (p) { ((unsigned*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p; }
    __forceinline GUnopenedFile() throw() {}
    virtual ~GUnopenedFile() throw(); virtual void GetFilePath(); virtual bool IsValid(); virtual void vf0C(); virtual int Tell(); virtual __int64 LTell(); virtual int GetLength(); virtual __int64 LGetLength(); virtual int GetErrorCode(); virtual int Write(const void*,int); virtual int Read(void*,int); virtual int SkipBytes(int); virtual int BytesAvailable(); virtual bool Flush(); virtual bool Seek(int,int); virtual __int64 LSeek(__int64,int); virtual bool ChangeSize(int); virtual int CopyFromStream(GFile*,int); virtual bool Close();
};
class GSysFile : public GDelegatedFile { public: GSysFile() throw(); virtual bool IsValid(); virtual int GetErrorCode(); virtual bool Close(); };
// FUNCTION: 0x0041BC30
bool GSysFile::Close() {
    if (IsValid()) {
        unk10->Close();
        GFile* file = new GUnopenedFile;
        if (unk10) {
            typedef void (__fastcall *Release)(GFile*, int);
            Release release = (*(Release**)((char*)unk10 + 8))[1];
            release(unk10, 0);
        }
        unk10 = file;
        return true;
    }
    return false;
}
