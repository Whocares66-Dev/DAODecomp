#include <string.h>
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); GRefCountBaseImpl() throw(); void SetRefCountMode(int) throw(); int pad04[3]; };
class GFile : public GRefCountBaseImpl {
public:
    GFile() throw();
    virtual void GetFilePath() = 0; virtual bool IsValid() = 0; virtual void vf0C() = 0; virtual int Tell() = 0; virtual __int64 LTell() = 0; virtual int GetLength() = 0; virtual __int64 LGetLength() = 0; virtual int GetErrorCode() = 0; virtual int Write(const void*,int) = 0; virtual int Read(void*,int) = 0; virtual int SkipBytes(int) = 0; virtual int BytesAvailable() = 0; virtual bool Flush() = 0; virtual bool Seek(int,int) = 0; virtual __int64 LSeek(__int64,int) = 0; virtual bool ChangeSize(int) = 0; virtual int CopyFromStream(GFile*,int) = 0; virtual bool Close() = 0;
};
__forceinline GFile::GFile() throw() { SetRefCountMode(1); }
class GDelegatedFile : public GFile { public: GFile* unk10; __forceinline GDelegatedFile() throw() { memset(&unk10, 0, sizeof(unk10)); } virtual ~GDelegatedFile() throw(); virtual void GetFilePath(); virtual bool IsValid(); virtual void vf0C(); virtual int Tell(); virtual __int64 LTell(); virtual int GetLength(); virtual __int64 LGetLength(); virtual int GetErrorCode(); virtual int Write(const void*,int); virtual int Read(void*,int); virtual int SkipBytes(int); virtual int BytesAvailable(); virtual bool Flush(); virtual bool Seek(int,int); virtual __int64 LSeek(__int64,int); virtual bool ChangeSize(int); virtual int CopyFromStream(GFile*,int); virtual bool Close(); };
class GSysFile : public GDelegatedFile {
public:
    virtual bool IsValid(); virtual int GetErrorCode(); virtual bool Close();

    void Open(const char*, int, int) throw();
    GSysFile(const char*, int, int);
};
// FUNCTION: 0x0041BCE0
GSysFile::GSysFile(const char* path, int mode, int flags) {


    Open(path, mode, flags);
}




