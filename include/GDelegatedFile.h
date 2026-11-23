#pragma once
#include "GFile.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

class GDelegatedFile : public GFile {
public:
 GDelegatedFile();
 virtual ~GDelegatedFile() throw();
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
 union { GFile* pFile; GFile* delegatedFile; GFile* file; GFile* unk10; GFile* GFileConstants; };
};
