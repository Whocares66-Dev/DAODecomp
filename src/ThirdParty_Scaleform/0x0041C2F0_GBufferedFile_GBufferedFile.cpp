#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

#include "GFile.h"
class GDelegatedFile : public GFile {
public:
    virtual void GetFilePath();
    virtual int IsValid();
    virtual bool vf0C();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const void*, int);
    virtual int Read(void*, int);
    virtual int SkipBytes(int);
    virtual int BytesAvailable();
    virtual bool Flush();
    virtual int Seek(int, int);
    virtual __int64 LSeek(__int64, int);
    virtual bool ChangeSize(int);
    virtual int CopyFromStream(GFile*, int);
    virtual bool Close();
    GFile* unk10;
};
void __stdcall FUN_00419260(void*);
typedef void (__fastcall *ReleaseFn)(GFile*, int);
class GBufferedFile : public GDelegatedFile {
public:
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int Write(const void*, int);
    virtual int Read(void*, int);
    virtual int SkipBytes(int);
    virtual int BytesAvailable();
    virtual bool Flush();
    virtual int Seek(int, int);
    virtual __int64 LSeek(__int64, int);
    virtual bool ChangeSize(int);
    virtual int CopyFromStream(GFile*, int);
    virtual bool Close();
    virtual ~GBufferedFile() throw();
    void FlushBuffer();
    void* unk14;
};
// FUNCTION: 0x0041C2F0
GBufferedFile::~GBufferedFile() throw() {
    if (unk10) FlushBuffer();
    if (unk14) FUN_00419260(unk14);
    if (unk10) {
        ReleaseFn* table = *(ReleaseFn**)((char*)unk10 + 8);
        table[1](unk10, 0);
    }
}
