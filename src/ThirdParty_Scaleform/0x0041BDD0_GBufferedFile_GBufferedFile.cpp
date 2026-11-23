#include <string.h>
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
    __forceinline GDelegatedFile() throw() { memset(&unk10, 0, sizeof(unk10)); }
    virtual ~GDelegatedFile() throw();
    GFile* unk10;
};
void* __stdcall FUN_00419250(unsigned, unsigned, unsigned) throw();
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
    GBufferedFile();
    virtual ~GBufferedFile() throw();
    void* unk14;
    int unk18, unk1C, unk20, unk24;
    unsigned __int64 unk28;
};
// FUNCTION: 0x0041BDD0
GBufferedFile::GBufferedFile() {
    void* p = FUN_00419250(0x1ff8, 0x20, 0);
    unk18 = 0;
    unk28 = 0;
    unk14 = p;
}



