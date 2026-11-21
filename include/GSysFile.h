#pragma once

#include <string.h>

class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); GRefCountBaseImpl() throw(); bool SetRefCountMode(unsigned int) throw(); int pad04[3]; };

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};
class GFileConstants {};
class GFile : public GRefCountBase<GFile>, public GFileConstants {
public:
    __forceinline GFile() throw() { SetRefCountMode(1); }
    virtual void GetFilePath() = 0; virtual int IsValid() = 0; virtual void vf0C() = 0; virtual int Tell() = 0; virtual __int64 LTell() = 0; virtual int GetLength() = 0; virtual __int64 LGetLength() = 0; virtual int GetErrorCode() = 0; virtual int Write(const void*,int) = 0; virtual int Read(void*,int) = 0; virtual int SkipBytes(int) = 0; virtual int BytesAvailable() = 0; virtual bool Flush() = 0; virtual bool Seek(int,int) = 0; virtual __int64 LSeek(__int64,int) = 0; virtual bool ChangeSize(int) = 0; virtual int CopyFromStream(GFile*,int) = 0; virtual bool Close() = 0;
};

template<class T> class GPtr {
public:
 T* pObject;
 __forceinline T* GetPtr() const { return pObject; }
 __forceinline operator T*() const { return pObject; }
 __forceinline T* operator->() const { return pObject; }
 __forceinline GPtr& operator=(T* other) { pObject = other; return *this; }
 __forceinline GPtr& operator=(T& other) {
  if (pObject) { typedef void (__fastcall *Release)(T*,int); Release release=(*(Release**)((char*)pObject+8))[1]; release(pObject,0); }
  pObject=&other; return *this;
 }
};

class GDelegatedFile : public GFile { public: GPtr<GFile> unk10; __forceinline GDelegatedFile() throw() { memset(&unk10, 0, sizeof(unk10)); } virtual ~GDelegatedFile() throw(); virtual void GetFilePath(); virtual int IsValid(); virtual void vf0C(); virtual int Tell(); virtual __int64 LTell(); virtual int GetLength(); virtual __int64 LGetLength(); virtual int GetErrorCode(); virtual int Write(const void*,int); virtual int Read(void*,int); virtual int SkipBytes(int); virtual int BytesAvailable(); virtual bool Flush(); virtual bool Seek(int,int); virtual __int64 LSeek(__int64,int); virtual bool ChangeSize(int); virtual int CopyFromStream(GFile*,int); virtual bool Close(); };

struct GFileStat {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

class GSysFile : public GDelegatedFile {
public:
    GSysFile() throw();
    GSysFile(const char*, int, int);
    virtual int IsValid();
    virtual int GetErrorCode();
    virtual bool Close();
    bool Open(const char*, int, int) throw();
    static bool GetFileStat(GFileStat*, const char*);
};

